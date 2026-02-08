#pragma once
#include <ll/api/mod/NativeMod.h>

namespace ddui_export {

class ModEntry {
public:
    static ModEntry& getInstance();
    ModEntry() : mSelf(*ll::mod::NativeMod::current()) {}
    [[nodiscard]] ll::mod::NativeMod& getSelf() const { return mSelf; }
    bool load();
    bool enable();
    bool disable();
private:
    ll::mod::NativeMod& mSelf;
};

} // namespace ddui_export
