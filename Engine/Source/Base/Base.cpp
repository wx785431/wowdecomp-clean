#include "Engine/Source/Base/Base.h"
#include "Engine/Source/Base/FileCache.h"
#include "Engine/Source/Base/Handle.h"
#include "Engine/Source/Base/Prop.h"
#include "Engine/Source/Base/RCString.h"

#if defined(__SANITIZE_ADDRESS__)
// 2026-11-29 诊断构建：ASan 默认参数。
// 客户端是 /SUBSYSTEM:WINDOWS，没有控制台，报告必须落盘才能取回：
//   log_path=asan_report  -> 客户端目录下 asan_report.<pid> 文件
//   detect_leaks=0        -> 不报告"内存泄漏"（进程退出时噪音很大）
//   halt_on_error=1       -> 第一次越界写/释放后使用就停下，保留第一现场
//   quarantine_size_mb=64 -> 释放后延迟复用，抓 use-after-free
extern "C" const char* __asan_default_options() {
    return "log_path=asan_report:detect_leaks=0:halt_on_error=1:"
           "quarantine_size_mb=64:malloc_context_size=20:"
           "print_stats=1:print_module_map=1";
}
#endif

void BaseDestroyContext() {
    HandleDestroy();
}

// VERIFY: 086892a1 manual
// OFFSET: 0x0047B750
void BaseDestroyGlobal() {
    BaseFileDestroy();
    PropDestroy();
    CStringManager::DestroyManager();
}

// VERIFY: 9f51e5ca auto
// OFFSET: 0x0047B760
void BaseInitializeContext() {
    HandleInitialize();
}

// VERIFY: 948397bb manual
// OFFSET: 0x0047B740
void BaseInitializeGlobal() {
    PropInitialize();
    BaseFileInitialize();
}
