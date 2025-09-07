#include <map>
#include "llvm/Pass.h"
#include "llvm/IR/Module.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Analysis/CFG.h"

using namespace llvm;

using ValueSet = SmallPtrSet<const Value *, 8>;
DenseMap<const Value *, ValueSet> pointsTo;

enum ConstraintType
{
	COPY,
	LOAD,
	STORE,
	DEREFERENCE,
	STRUCTCOPY,
	STRUCTDEREF,
	STRUCTSTORE
};

struct PointsToConstraint
{
	const StoreInst *SI;
	ConstraintType type;
	PointsToConstraint(const StoreInst *_SI, ConstraintType _type) : SI(_SI), type(_type) {}
};

class PointerAnalysis
{

	const Function &Fn;

public:
	PointerAnalysis(const Function &F) : Fn(F)
	{
		initPointsToSets();
		buildPointsToSets();
	}

	void initPointsToSets()
	{

		std::vector<const AllocaInst *> allAllocations;
		std::vector<const GlobalVariable *> globalVars;
		llvm::DenseMap<const Value *, SmallPtrSet<const Value *, 8>> pointsTo;
		std::map<StringRef, Value *> programVariables;
		std::vector<PointsToConstraint *> pointsToConstraintVector;

		// Get the Global Variables.
		const Module *m = Fn.getParent();

		for (const GlobalVariable &gv : m->globals())
		{
			pointsTo[&gv];
			if (gv.hasName())
			{
				programVariables[gv.getName()] = const_cast<llvm::GlobalVariable*>(&gv);
			}
		}

		for (auto &BB : Fn)
		{
			for (auto &I : BB)
			{
				// Get all the memory obejects.
				for (DbgVariableRecord &DVR : filterDbgVars(I.getDbgRecordRange()))
					programVariables[DVR.getVariable()->getName()] = DVR.getAddress();

				if (auto *AI = dyn_cast<AllocaInst>(&I))
					pointsTo[AI];

				if (auto *SI = dyn_cast<StoreInst>(&I))
				{
					const Value *src = SI->getValueOperand();
					const Value *dst = SI->getPointerOperand();

					if (!src->getType()->isPointerTy())
						continue;

					if (isa<AllocaInst>(src))
					{
						errs() << "a=&x; Dereference\n";
						pointsToConstraintVector.push_back(new PointsToConstraint(SI, DEREFERENCE));
					}

					else if (isa<GetElementPtrInst>(src))
					{
						errs() << "a=&node.x; Struct Dereference\n";
						pointsToConstraintVector.push_back(new PointsToConstraint(SI, STRUCTDEREF));
					}

					else if ((isa<LoadInst>(src) || isa<GetElementPtrInst>(src)) && (isa<AllocaInst>(dst) || isa<GlobalVariable>(dst)))
					{

						if (const LoadInst *LI = dyn_cast<LoadInst>(src))
						{
							const LoadInst *srcLoadInst = dyn_cast<LoadInst>(src);
							const Value *loadSrc = srcLoadInst->getOperand(0);

							if (isa<AllocaInst>(loadSrc) || isa<GlobalVariable>(loadSrc))
							{
								errs() << "a=b; Copy\n";
								pointsToConstraintVector.push_back(new PointsToConstraint(SI, COPY));
							}

							else if (isa<LoadInst>(loadSrc))
							{
								errs() << "a=*b; Load\n";
								pointsToConstraintVector.push_back(new PointsToConstraint(SI, LOAD));
							}

							else if (isa<GetElementPtrInst>(loadSrc))
							{
								errs() << "a=node.ptr1; Struct Copy\n";
								pointsToConstraintVector.push_back(new PointsToConstraint(SI, STRUCTCOPY));
							}

							else
								errs() << "Error: Not Handled Inside!\n";
						}

						else if (const GetElementPtrInst *GEP = dyn_cast<GetElementPtrInst>(src))
						{
							const GetElementPtrInst *srcGEPInst = dyn_cast<GetElementPtrInst>(src);
							const Value *GEPSrc = srcGEPInst->getOperand(0);

							// a = b; Copy;
							errs() << "a=b; Copy";
							pointsToConstraintVector.push_back(new PointsToConstraint(SI, COPY));
						}

						else
							errs() << "Not Implemented\n";
					}

					else if (isa<LoadInst>(dst) && isa<LoadInst>(src))
					{
						pointsToConstraintVector.push_back(new PointsToConstraint(SI, STORE));
						errs() << "*a=b Store\n";
					}

					else if (isa<GetElementPtrInst>(dst) && isa<LoadInst>(src))
					{
						pointsToConstraintVector.push_back(new PointsToConstraint(SI, STRUCTSTORE));
						errs() << "node.ptr=b; STRUCTSTORE\n";
					}

					else
						errs() << "Error: Not Handled!\n";
				}
			}
		}

		// Iterate over the pointsToConstains untill no chance.
		bool changed = true;

		while (changed)
		{
			changed = false;
			for (PointsToConstraint *ptc : pointsToConstraintVector)
			{

				const Value *src = ptc->SI->getValueOperand();
				const Value *dst = ptc->SI->getPointerOperand();

				switch (ptc->type)
				{
				case DEREFERENCE:
				{
					if (pointsTo[dst].count(src) == 0)
					{
						changed = true;
						pointsTo[dst].insert(src);
					}
				}
				break;

				case COPY:
				{

					if (const LoadInst *LI = dyn_cast<LoadInst>(src))
					{
						const LoadInst *srcLoadInst = dyn_cast<LoadInst>(src);
						const Value *loadSrc = srcLoadInst->getOperand(0);
						const Value *srcObj = nullptr;

						if (const AllocaInst *AI = dyn_cast<AllocaInst>(loadSrc))
							srcObj = AI;

						else if (const GlobalVariable *GV = dyn_cast<GlobalVariable>(loadSrc))
							srcObj = GV;

						for (auto ptr : pointsTo[srcObj])
						{
							if (pointsTo[dst].count(ptr) == 0)
							{
								changed = true;
								pointsTo[dst].insert(ptr);
							}
						}
					}

					else
						errs() << "Not Handled at Solver\n";
				}
				break;

				case LOAD:
				{
					const LoadInst *srcLoadInst = dyn_cast<LoadInst>(src);
					const Value *loadSrc = srcLoadInst->getOperand(0);
					const LoadInst *srcObjLoad = dyn_cast<LoadInst>(loadSrc);
					const AllocaInst *obj = dyn_cast<AllocaInst>(srcObjLoad->getOperand(0));

					for (auto ptr : pointsTo[obj])
					{
						for (auto ptrPtr : pointsTo[ptr])
						{
							if (pointsTo[dst].count(ptrPtr) == 0)
							{
								changed = true;
								pointsTo[dst].insert(ptrPtr);
							}
						}
					}
				}
				break;

				case STORE:
				{
					const LoadInst *srcLoadInst = dyn_cast<LoadInst>(src);
					const LoadInst *dstLoadInst = dyn_cast<LoadInst>(dst);

					if (const AllocaInst *srcObj = dyn_cast<AllocaInst>(srcLoadInst->getOperand(0)))
					{
						const AllocaInst *dstObj = dyn_cast<AllocaInst>(dstLoadInst->getOperand(0));

						for (auto dstPtr : pointsTo[dstObj])
						{

							for (auto srcPtr : pointsTo[srcObj])
							{
								if (pointsTo[dstPtr].count(srcPtr) == 0)
								{
									changed = true;

									pointsTo[dstPtr].insert(srcPtr);
								}
							}
						}
					}
					else if (const LoadInst *srcLoad = dyn_cast<LoadInst>(srcLoadInst->getOperand(0)))
					{
						const AllocaInst *srcObj = dyn_cast<AllocaInst>(srcLoad->getOperand(0));
						const AllocaInst *dstObj = dyn_cast<AllocaInst>(dstLoadInst->getOperand(0));

						for (auto dstPtr : pointsTo[dstObj])
						{

							for (auto srcPtr : pointsTo[srcObj])
							{
								if (pointsTo[dstPtr].count(srcPtr) == 0)
								{
									changed = true;

									pointsTo[dstPtr].insert(srcPtr);
								}
							}
						}
					}
				}
				break;

				case STRUCTCOPY:
				{
					if (const LoadInst *srcLoadInst = dyn_cast<LoadInst>(src))
					{
						if (const GetElementPtrInst *gEPInst = dyn_cast<GetElementPtrInst>(srcLoadInst))
						{
							for (auto srcPtr : pointsTo[gEPInst->getOperand(0)])
							{
								if (pointsTo[dst].count(srcPtr) == 0)
								{
									changed = true;
									pointsTo[dst].insert(srcPtr);
								}
							}
						}
					}

					else
						errs() << "Not Implemented in Struct Copy\n";
				}
				break;

				case STRUCTSTORE:
				{
					const LoadInst *ldSrcInst = dyn_cast<LoadInst>(src);
					const GetElementPtrInst *gepDstInst = dyn_cast<GetElementPtrInst>(dst);

					for (auto srcPtr : pointsTo[ldSrcInst->getOperand(0)])
					{

						if (pointsTo[gepDstInst->getOperand(0)].count(srcPtr) == 0)
						{
							changed = true;
							pointsTo[gepDstInst->getOperand(0)].insert(srcPtr);
						}
					}
				}
				break;

				case STRUCTDEREF:
				{
					const GetElementPtrInst *gepSrcInst = dyn_cast<GetElementPtrInst>(src);
					const AllocaInst *allocaDst = dyn_cast<AllocaInst>(dst);

					if (pointsTo[allocaDst].count(gepSrcInst->getOperand(0)) == 0)
						pointsTo[allocaDst].insert(gepSrcInst->getOperand(0));
				}
				}
			}
		}

		StringRef varA = "a";
		StringRef varB = "b";

		const Value *valA = programVariables[varA];
		const Value *valB = programVariables[varB];

		llvm::errs() << "Val A: " << valA << "\n";

		auto itA = pointsTo.find(valA);
		auto itB = pointsTo.find(valB);

		if (itA != pointsTo.end() && itB != pointsTo.end())
		{
			const ValueSet &setA = itA->second;
			const ValueSet &setB = itB->second;

			// Collect intersection
			std::vector<std::string> names;
			for (const Value *v : setA)
			{
				if (setB.count(v))
				{
					if (v->hasName())
					{
						names.push_back(v->getName().str());
					}
					else
					{
						for (const auto &entry : programVariables)
						{
							if (entry.second == v)
							{
								names.push_back(entry.first.str());
								break;
							}
						}
					}
				}
			}

			// Sort lexicographically
			std::sort(names.begin(), names.end());

			// Print
			llvm::errs()  << "{ ";
			if (names.empty())
			{
				llvm::errs() << "}";
			}
			else
			{
				for (size_t i = 0; i < names.size(); i++)
				{
					llvm::errs() << names[i];
					if (i + 1 < names.size())
						llvm::errs() << " ";
				}
				llvm::errs() << " }";
			}
			llvm::errs() << "\n";
		}
		else
		{
			llvm::errs() << "One or both variables not found in points-to map.\n";
		}

		for (auto &entry : pointsTo)
		{
			const Value *key = entry.first;
			const ValueSet &targets = entry.second;

			// Print the key
			llvm::errs() << "Points-to set for: ";
			if (key->hasName())
				llvm::errs() << key->getName();
			else
			{
				for (const auto &entry : programVariables)
				{
					if (entry.second == key)
					{
						StringRef key = entry.first;
						llvm::errs() << key;
						break;
					}
				}
			}

			llvm::errs() << " -> { ";

			// Print the values in the set
			for (const Value *v : targets)
			{
				if (v->hasName())
					llvm::errs() << v->getName() << " ";
				else
				{
					for (const auto &entry : programVariables)
					{
						if (entry.second == v)
						{
							StringRef key = entry.first;
							llvm::errs() << key << ", ";
							break;
						}
					}
				}
			}

			llvm::errs() << "}\n";
		}
	}

	void buildPointsToSets()
	{
	}
};

// Pointer Analysis
void analyseFunction(Module &M)
{

	std::map<StringRef, Value *> programVariables;
	for (Function &F : M)
	{
		PointerAnalysis andersen(F);
	}
}

// Registering the Function Pass (Don't change any code below)
class RangeAnalysisPass : public PassInfoMixin<RangeAnalysisPass>
{
public:
	static bool isRequired() { return true; }

	PreservedAnalyses run(Module &M, ModuleAnalysisManager &AM)
	{
		analyseFunction(M);
		return PreservedAnalyses::all();
	};
};

extern "C" LLVM_ATTRIBUTE_WEAK ::llvm::PassPluginLibraryInfo
llvmGetPassPluginInfo()
{
	return {
		.APIVersion = LLVM_PLUGIN_API_VERSION,
		.PluginName = "Pointer Analysis Pass",
		.PluginVersion = "v0.1",
		.RegisterPassBuilderCallbacks = [](PassBuilder &PB)
		{
			PB.registerPipelineParsingCallback(
				[](StringRef Name, ModulePassManager &MPM, ArrayRef<PassBuilder::PipelineElement>)
				{
					if (Name == "pointer-analysis")
					{
						MPM.addPass(RangeAnalysisPass());
						return true;
					}
					return false;
				});
		}};
}
