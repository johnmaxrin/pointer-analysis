; ModuleID = 'testcases/testcase3.c'
source_filename = "testcases/testcase3.c"
target datalayout = "e-m:o-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-n32:64-S128-Fn32"
target triple = "arm64-apple-macosx15.0.0"

; Function Attrs: noinline nounwind optnone ssp uwtable(sync)
define i32 @main() #0 !dbg !10 {
  %1 = alloca i32, align 4
  %2 = alloca i32, align 4
  %3 = alloca i32, align 4
  %4 = alloca i32, align 4
  %5 = alloca ptr, align 8
  %6 = alloca ptr, align 8
  %7 = alloca ptr, align 8
  %8 = alloca ptr, align 8
  store i32 0, ptr %1, align 4
    #dbg_declare(ptr %2, !15, !DIExpression(), !16)
    #dbg_declare(ptr %3, !17, !DIExpression(), !18)
    #dbg_declare(ptr %4, !19, !DIExpression(), !20)
    #dbg_declare(ptr %5, !21, !DIExpression(), !23)
    #dbg_declare(ptr %6, !24, !DIExpression(), !25)
    #dbg_declare(ptr %7, !26, !DIExpression(), !27)
    #dbg_declare(ptr %8, !28, !DIExpression(), !30)
  %9 = load ptr, ptr %7, align 8, !dbg !31
  %10 = load ptr, ptr %8, align 8, !dbg !32
  store ptr %9, ptr %10, align 8, !dbg !33
  store ptr %3, ptr %6, align 8, !dbg !34
  %11 = load ptr, ptr %8, align 8, !dbg !35
  %12 = load ptr, ptr %11, align 8, !dbg !36
  store ptr %12, ptr %6, align 8, !dbg !37
  store ptr %5, ptr %8, align 8, !dbg !38
  store ptr %2, ptr %5, align 8, !dbg !39
  %13 = load ptr, ptr %7, align 8, !dbg !40
  %14 = load ptr, ptr %8, align 8, !dbg !41
  store ptr %13, ptr %14, align 8, !dbg !42
  %15 = load ptr, ptr %8, align 8, !dbg !43
  store ptr %15, ptr %7, align 8, !dbg !44
  store ptr %4, ptr %7, align 8, !dbg !45
  ret i32 0, !dbg !46
}

attributes #0 = { noinline nounwind optnone ssp uwtable(sync) "frame-pointer"="non-leaf" "no-trapping-math"="true" "stack-protector-buffer-size"="8" "target-cpu"="apple-m1" "target-features"="+aes,+altnzcv,+ccdp,+ccidx,+ccpp,+complxnum,+crc,+dit,+dotprod,+flagm,+fp-armv8,+fp16fml,+fptoint,+fullfp16,+jsconv,+lse,+neon,+pauth,+perfmon,+predres,+ras,+rcpc,+rdm,+sb,+sha2,+sha3,+specrestrict,+ssbs,+v8.1a,+v8.2a,+v8.3a,+v8.4a,+v8a,+zcm,+zcz" }

!llvm.module.flags = !{!0, !1, !2, !3, !4, !5, !6}
!llvm.dbg.cu = !{!7}
!llvm.ident = !{!9}

!0 = !{i32 2, !"SDK Version", [2 x i32] [i32 15, i32 4]}
!1 = !{i32 7, !"Dwarf Version", i32 5}
!2 = !{i32 2, !"Debug Info Version", i32 3}
!3 = !{i32 1, !"wchar_size", i32 4}
!4 = !{i32 8, !"PIC Level", i32 2}
!5 = !{i32 7, !"uwtable", i32 1}
!6 = !{i32 7, !"frame-pointer", i32 1}
!7 = distinct !DICompileUnit(language: DW_LANG_C11, file: !8, producer: "Homebrew clang version 20.1.5", isOptimized: false, runtimeVersion: 0, emissionKind: FullDebug, splitDebugInlining: false, nameTableKind: Apple, sysroot: "/Library/Developer/CommandLineTools/SDKs/MacOSX15.sdk", sdk: "MacOSX15.sdk")
!8 = !DIFile(filename: "testcases/testcase3.c", directory: "/Users/60b36t/Desktop/pointer-analysis-1", checksumkind: CSK_MD5, checksum: "7f1f0bbc51ccd51c9253289478a6cc79")
!9 = !{!"Homebrew clang version 20.1.5"}
!10 = distinct !DISubprogram(name: "main", scope: !8, file: !8, line: 1, type: !11, scopeLine: 2, spFlags: DISPFlagDefinition, unit: !7, retainedNodes: !14)
!11 = !DISubroutineType(types: !12)
!12 = !{!13}
!13 = !DIBasicType(name: "int", size: 32, encoding: DW_ATE_signed)
!14 = !{}
!15 = !DILocalVariable(name: "x", scope: !10, file: !8, line: 3, type: !13)
!16 = !DILocation(line: 3, column: 9, scope: !10)
!17 = !DILocalVariable(name: "y", scope: !10, file: !8, line: 3, type: !13)
!18 = !DILocation(line: 3, column: 11, scope: !10)
!19 = !DILocalVariable(name: "z", scope: !10, file: !8, line: 3, type: !13)
!20 = !DILocation(line: 3, column: 13, scope: !10)
!21 = !DILocalVariable(name: "a", scope: !10, file: !8, line: 4, type: !22)
!22 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: !13, size: 64)
!23 = !DILocation(line: 4, column: 10, scope: !10)
!24 = !DILocalVariable(name: "b", scope: !10, file: !8, line: 4, type: !22)
!25 = !DILocation(line: 4, column: 14, scope: !10)
!26 = !DILocalVariable(name: "c", scope: !10, file: !8, line: 4, type: !22)
!27 = !DILocation(line: 4, column: 18, scope: !10)
!28 = !DILocalVariable(name: "p", scope: !10, file: !8, line: 5, type: !29)
!29 = !DIDerivedType(tag: DW_TAG_pointer_type, baseType: !22, size: 64)
!30 = !DILocation(line: 5, column: 11, scope: !10)
!31 = !DILocation(line: 7, column: 10, scope: !10)
!32 = !DILocation(line: 7, column: 6, scope: !10)
!33 = !DILocation(line: 7, column: 8, scope: !10)
!34 = !DILocation(line: 8, column: 7, scope: !10)
!35 = !DILocation(line: 9, column: 10, scope: !10)
!36 = !DILocation(line: 9, column: 9, scope: !10)
!37 = !DILocation(line: 9, column: 7, scope: !10)
!38 = !DILocation(line: 10, column: 7, scope: !10)
!39 = !DILocation(line: 11, column: 7, scope: !10)
!40 = !DILocation(line: 12, column: 10, scope: !10)
!41 = !DILocation(line: 12, column: 6, scope: !10)
!42 = !DILocation(line: 12, column: 8, scope: !10)
!43 = !DILocation(line: 13, column: 9, scope: !10)
!44 = !DILocation(line: 13, column: 7, scope: !10)
!45 = !DILocation(line: 14, column: 7, scope: !10)
!46 = !DILocation(line: 16, column: 5, scope: !10)
