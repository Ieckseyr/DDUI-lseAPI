#include "ModEntry.h"
#include "DDUIExporter.h"
#include "FormStore.h"
#include <ll/api/mod/RegisterHelper.h>

namespace ddui_export {

ModEntry& ModEntry::getInstance() {
    static ModEntry instance;
    return instance;
}

bool ModEntry::load() {
    getSelf().getLogger().info("DDUI LSE Export loading...");
    return true;
}

bool ModEntry::enable() {
    auto& logger = getSelf().getLogger();
    logger.info("DDUI LSE Export enabling...");
    DDUIExporter::exportAll();
    logger.info("DDUI LSE Export enabled.");
    return true;
}

bool ModEntry::disable() {
    auto& logger = getSelf().getLogger();
    logger.info("DDUI LSE Export disabling...");
    FormStore::getInstance().clear();
    logger.info("DDUI LSE Export disabled.");
    return true;
}

} // namespace ddui_export

LL_REGISTER_MOD(ddui_export::ModEntry, ddui_export::ModEntry::getInstance());
