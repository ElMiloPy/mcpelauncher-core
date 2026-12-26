#include <mcpelauncher/hook_win32.h>
#include <elf_loader_win32.h>
#include <log.h>

#include <cstring>

HookManager HookManager::instance;

void HookManager::addLibrary(void* /*handle*/) {}

void HookManager::removeLibrary(void* /*handle*/) {}

HookManager::HookInstance* HookManager::createHook(void* lib, const char* symbolName,
                                                   void* replacement, void** orig) {
    auto* inst = new HookInstance();
    inst->lib = lib;
    inst->symbolName = symbolName ? symbolName : "";
    inst->replacement = replacement;
    inst->orig = orig;
    if (!win32port::win32_elf_patch_symbol(
            static_cast<win32port::Win32ElfHandle*>(lib), inst->symbolName,
            replacement, &inst->original)) {
        Log::warn("Hook", "No GOT slot patched for symbol %s", inst->symbolName.c_str());
    }
    if (orig)
        *orig = inst->original;
    return inst;
}

HookManager::HookInstance* HookManager::createHook(void* lib, std::uint32_t /*symbolIndex*/,
                                                   void* replacement, void** orig) {
    // Index-based hooks are not resolvable without the dynsym walk;
    // fall back to a no-op hook that returns the replacement.
    auto* inst = new HookInstance();
    inst->lib = lib;
    inst->replacement = replacement;
    inst->orig = orig;
    return inst;
}

void HookManager::deleteHook(HookInstance* hook) {
    if (!hook)
        return;
    if (hook->original && !hook->symbolName.empty())
        win32port::win32_elf_patch_symbol(
            static_cast<win32port::Win32ElfHandle*>(hook->lib), hook->symbolName,
            hook->original, nullptr);
    delete hook;
}

void HookManager::applyHooks() {}

std::string HookManager::translateConstructorName(const char* name) {
    // C++ constructor thunks (_ZN...C1Ev / C2Ev) map to the same
    // mangled name in the dynsym table; return it unchanged.
    return name ? std::string(name) : std::string();
}
