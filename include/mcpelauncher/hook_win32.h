#pragma once

// Windows HookManager: patches GOT/JUMP_SLOT slots in the loaded
// image via win32_elf_patch_symbol instead of walking Bionic's
// dynamic symbol tables. Hooks are applied immediately on creation.
#include <cstdint>
#include <string>
#include <vector>

class HookManager {

public:
    struct HookInstance {
        void* lib = nullptr;
        std::string symbolName;
        void* replacement = nullptr;
        void** orig = nullptr;
        void* original = nullptr;
    };

    static HookManager instance;

    void addLibrary(void* handle);
    void removeLibrary(void* handle);

    HookInstance* createHook(void* lib, const char* symbolName, void* replacement, void** orig);
    HookInstance* createHook(void* lib, std::uint32_t symbolIndex, void* replacement, void** orig);

    void deleteHook(HookInstance* hook);
    void applyHooks();

    static std::string translateConstructorName(const char* name);
};
