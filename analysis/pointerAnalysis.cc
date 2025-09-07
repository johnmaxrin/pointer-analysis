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
		// READ THIS
		// You are free to use any data structures or logic to implement Andersen’s Analysis.
		// In LLVM IR, each allocated variable has an SSA value (e.g., %2, %3) represented by a Value.
		// The address of this Value, Value* is what we use as the key in the pointsTo map.
		// Example: if "a" corresponds to %2 at 0x123 (Value*) and "b" to %3 at 0x456,
		// and if "a" points to "b", then pointsTo[0x123] should contain 0x456.

		llvm::DenseMap<const Value *, SmallPtrSet<const Value *, 8>> pointsTo; /* You MUST use this Map*/

		// You don’t need to handle conversion from addresses back to variable names.
		// The code below will take care of that automatically as long as you correctly
		// populate the pointsTo map.

		// Write your code here (or anywhere you prefer), just make sure to
		// populate the pointsTo map with the correct values.




		// Do not modify the code below.
		std::map<StringRef, Value *> programVariables;
		const Module *m = Fn.getParent();

		for (const GlobalVariable &gv : m->globals())
		{
			if (gv.hasName())
			{
				programVariables[gv.getName()] = const_cast<llvm::GlobalVariable *>(&gv);
			}
		}

		for (auto &BB : Fn)
		{
			for (auto &I : BB)
			{
				// Get all the memory obejects.
				for (DbgVariableRecord &DVR : filterDbgVars(I.getDbgRecordRange()))
					programVariables[DVR.getVariable()->getName()] = DVR.getAddress();
			}
		}

		StringRef varA = "a";
		StringRef varB = "b";

		const Value *valA = programVariables[varA];
		const Value *valB = programVariables[varB];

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

			std::sort(names.begin(), names.end());

			// Print
			llvm::errs() << "{ ";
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
			llvm::errs() << "Did you forget to actually implement the pass? 🙂\n";
		}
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
