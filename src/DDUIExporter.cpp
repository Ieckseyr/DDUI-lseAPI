#include "DDUIExporter.h"
#include "FormStore.h"
#include "FormInterceptor.h"
#include "ModEntry.h"

#include <RemoteCallAPI.h>
#include <ll/api/form/SimpleForm.h>
#include <ll/api/form/CustomForm.h>
#include <ll/api/form/ModalForm.h>
#include <ll/api/service/Bedrock.h>
#include <mc/world/level/Level.h>
#include <mc/world/actor/player/Player.h>

namespace ddui_export {

static constexpr const char* NS_SIMPLE = "DDUI_Simple";
static constexpr const char* NS_CUSTOM = "DDUI_Custom";
static constexpr const char* NS_MODAL  = "DDUI_Modal";

static Player* getPlayer(std::string const& name) {
    auto level = ll::service::getLevel();
    if (!level) return nullptr;
    return level->getPlayer(name);
}

static std::string playerName(Player& p) {
    return p.getRealName();
}

void DDUIExporter::exportAll() {
    auto& logger = ModEntry::getInstance().getSelf().getLogger();
    logger.info("Exporting DDUI functions to LegacyRemoteCall...");
    exportSimpleForm();
    exportCustomForm();
    exportModalForm();
    exportInterceptor();
    exportRawForms();
    logger.info("All DDUI functions exported.");
}

void DDUIExporter::exportSimpleForm() {
    auto& store = FormStore::getInstance();

    RemoteCall::exportAs(NS_SIMPLE, "create",
        [&store](std::string const& title) -> int64_t {
            return store.createSimple(title);
        });

    RemoteCall::exportAs(NS_SIMPLE, "setTitle",
        [&store](int64_t id, std::string const& title) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::SimpleForm>>(v);
            if (!form) return false;
            (*form)->setTitle(title);
            return true;
        });

    RemoteCall::exportAs(NS_SIMPLE, "setContent",
        [&store](int64_t id, std::string const& content) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::SimpleForm>>(v);
            if (!form) return false;
            (*form)->setContent(content);
            return true;
        });

    RemoteCall::exportAs(NS_SIMPLE, "appendHeader",
        [&store](int64_t id, std::string const& text) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::SimpleForm>>(v);
            if (!form) return false;
            (*form)->appendHeader(text);
            return true;
        });

    RemoteCall::exportAs(NS_SIMPLE, "appendLabel",
        [&store](int64_t id, std::string const& text) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::SimpleForm>>(v);
            if (!form) return false;
            (*form)->appendLabel(text);
            return true;
        });

    RemoteCall::exportAs(NS_SIMPLE, "appendDivider",
        [&store](int64_t id) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::SimpleForm>>(v);
            if (!form) return false;
            (*form)->appendDivider();
            return true;
        });

    RemoteCall::exportAs(NS_SIMPLE, "appendButton",
        [&store](int64_t id, std::string const& text,
                 std::string const& imageData, std::string const& imageType) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::SimpleForm>>(v);
            if (!form) return false;
            if (imageData.empty()) {
                (*form)->appendButton(text);
            } else {
                (*form)->appendButton(text, imageData, imageType);
            }
            return true;
        });

    RemoteCall::exportAs(NS_SIMPLE, "sendTo",
        [&store](int64_t id, std::string const& playerName,
                 std::string const& cbNs, std::string const& cbFn) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::SimpleForm>>(v);
            if (!form) return false;
            auto* player = getPlayer(playerName);
            if (!player) return false;

            std::string ns = cbNs, fn = cbFn;
            (*form)->sendTo(*player, [ns, fn](Player& p, int sel, ll::form::FormCancelReason reason) {
                if (ns.empty() || fn.empty()) return;
                if (!RemoteCall::hasFunc(ns, fn)) return;
                try {
                    int selection = sel;
                    if (reason.has_value()) selection = -1;
                    RemoteCall::importAs<void(std::string const&, int)>(ns, fn)(p.getRealName(), selection);
                } catch (...) {}
            });
            return true;
        });

    RemoteCall::exportAs(NS_SIMPLE, "sendUpdate",
        [&store](int64_t id, std::string const& playerName,
                 std::string const& cbNs, std::string const& cbFn) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::SimpleForm>>(v);
            if (!form) return false;
            auto* player = getPlayer(playerName);
            if (!player) return false;

            std::string ns = cbNs, fn = cbFn;
            (*form)->sendUpdate(*player, [ns, fn](Player& p, int sel, ll::form::FormCancelReason reason) {
                if (ns.empty() || fn.empty()) return;
                if (!RemoteCall::hasFunc(ns, fn)) return;
                try {
                    int selection = sel;
                    if (reason.has_value()) selection = -1;
                    RemoteCall::importAs<void(std::string const&, int)>(ns, fn)(p.getRealName(), selection);
                } catch (...) {}
            });
            return true;
        });

    RemoteCall::exportAs(NS_SIMPLE, "destroy",
        [&store](int64_t id) -> bool {
            return store.remove(id);
        });
}

void DDUIExporter::exportCustomForm() {
    auto& store = FormStore::getInstance();

    RemoteCall::exportAs(NS_CUSTOM, "create",
        [&store](std::string const& title) -> int64_t {
            return store.createCustom(title);
        });

    RemoteCall::exportAs(NS_CUSTOM, "setTitle",
        [&store](int64_t id, std::string const& title) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->setTitle(title);
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "setSubmitButton",
        [&store](int64_t id, std::string const& text) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->setSubmitButton(text);
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "appendHeader",
        [&store](int64_t id, std::string const& text) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->appendHeader(text);
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "appendLabel",
        [&store](int64_t id, std::string const& text) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->appendLabel(text);
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "appendDivider",
        [&store](int64_t id) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->appendDivider();
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "appendInput",
        [&store](int64_t id, std::string const& name, std::string const& text,
                 std::string const& placeholder, std::string const& defaultVal,
                 std::string const& tooltip) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->appendInput(name, text, placeholder, defaultVal, tooltip);
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "appendToggle",
        [&store](int64_t id, std::string const& name, std::string const& text,
                 bool defaultVal, std::string const& tooltip) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->appendToggle(name, text, defaultVal, tooltip);
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "appendDropdown",
        [&store](int64_t id, std::string const& name, std::string const& text,
                 std::vector<std::string> options, int defaultIdx,
                 std::string const& tooltip) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->appendDropdown(name, text, options, static_cast<size_t>(defaultIdx), tooltip);
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "appendSlider",
        [&store](int64_t id, std::string const& name, std::string const& text,
                 double min, double max, double step, double defaultVal,
                 std::string const& tooltip) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->appendSlider(name, text, min, max, step, defaultVal, tooltip);
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "appendStepSlider",
        [&store](int64_t id, std::string const& name, std::string const& text,
                 std::vector<std::string> steps, int defaultIdx,
                 std::string const& tooltip) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            (*form)->appendStepSlider(name, text, steps, static_cast<size_t>(defaultIdx), tooltip);
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "sendTo",
        [&store](int64_t id, std::string const& playerName,
                 std::string const& cbNs, std::string const& cbFn) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            auto* player = getPlayer(playerName);
            if (!player) return false;

            std::string ns = cbNs, fn = cbFn;
            (*form)->sendTo(*player, [ns, fn](Player& p, ll::form::CustomFormResult const& result,
                                              ll::form::FormCancelReason reason) {
                if (ns.empty() || fn.empty()) return;
                if (!RemoteCall::hasFunc(ns, fn)) return;
                try {
                    if (reason.has_value() || !result.has_value()) {
                        RemoteCall::importAs<void(std::string const&, std::string const&)>(ns, fn)(
                            p.getRealName(), "");
                        return;
                    }
                    std::string json = "{";
                    bool first = true;
                    for (auto const& [key, val] : result.value()) {
                        if (!first) json += ",";
                        first = false;
                        json += "\"" + key + "\":";
                        if (auto* s = std::get_if<std::string>(&val)) {
                            json += "\"";
                            for (char c : *s) {
                                if (c == '"') json += "\\\"";
                                else if (c == '\\') json += "\\\\";
                                else if (c == '\n') json += "\\n";
                                else json += c;
                            }
                            json += "\"";
                        } else if (auto* u = std::get_if<uint64>(&val)) {
                            json += std::to_string(*u);
                        } else if (auto* d = std::get_if<double>(&val)) {
                            json += std::to_string(*d);
                        }
                    }
                    json += "}";
                    RemoteCall::importAs<void(std::string const&, std::string const&)>(ns, fn)(
                        p.getRealName(), json);
                } catch (...) {}
            });
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "sendUpdate",
        [&store](int64_t id, std::string const& playerName,
                 std::string const& cbNs, std::string const& cbFn) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return false;
            auto* player = getPlayer(playerName);
            if (!player) return false;

            std::string ns = cbNs, fn = cbFn;
            (*form)->sendUpdate(*player, [ns, fn](Player& p, ll::form::CustomFormResult const& result,
                                                  ll::form::FormCancelReason reason) {
                if (ns.empty() || fn.empty()) return;
                if (!RemoteCall::hasFunc(ns, fn)) return;
                try {
                    if (reason.has_value() || !result.has_value()) {
                        RemoteCall::importAs<void(std::string const&, std::string const&)>(ns, fn)(
                            p.getRealName(), "");
                        return;
                    }
                    std::string json = "{";
                    bool first = true;
                    for (auto const& [key, val] : result.value()) {
                        if (!first) json += ",";
                        first = false;
                        json += "\"" + key + "\":";
                        if (auto* s = std::get_if<std::string>(&val)) {
                            json += "\"";
                            for (char c : *s) {
                                if (c == '"') json += "\\\"";
                                else if (c == '\\') json += "\\\\";
                                else if (c == '\n') json += "\\n";
                                else json += c;
                            }
                            json += "\"";
                        } else if (auto* u = std::get_if<uint64>(&val)) {
                            json += std::to_string(*u);
                        } else if (auto* d = std::get_if<double>(&val)) {
                            json += std::to_string(*d);
                        }
                    }
                    json += "}";
                    RemoteCall::importAs<void(std::string const&, std::string const&)>(ns, fn)(
                        p.getRealName(), json);
                } catch (...) {}
            });
            return true;
        });

    RemoteCall::exportAs(NS_CUSTOM, "getFormData",
        [&store](int64_t id) -> std::string {
            auto* v = store.get(id);
            if (!v) return "";
            auto* form = std::get_if<std::shared_ptr<ll::form::CustomForm>>(v);
            if (!form) return "";
            return (*form)->getFormData();
        });

    RemoteCall::exportAs(NS_CUSTOM, "destroy",
        [&store](int64_t id) -> bool {
            return store.remove(id);
        });
}

void DDUIExporter::exportModalForm() {
    auto& store = FormStore::getInstance();

    RemoteCall::exportAs(NS_MODAL, "create",
        [&store](std::string const& title, std::string const& content,
                 std::string const& btn1, std::string const& btn2) -> int64_t {
            return store.createModal(title, content, btn1, btn2);
        });

    RemoteCall::exportAs(NS_MODAL, "setTitle",
        [&store](int64_t id, std::string const& title) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::ModalForm>>(v);
            if (!form) return false;
            (*form)->setTitle(title);
            return true;
        });

    RemoteCall::exportAs(NS_MODAL, "setContent",
        [&store](int64_t id, std::string const& content) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::ModalForm>>(v);
            if (!form) return false;
            (*form)->setContent(content);
            return true;
        });

    RemoteCall::exportAs(NS_MODAL, "setUpperButton",
        [&store](int64_t id, std::string const& text) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::ModalForm>>(v);
            if (!form) return false;
            (*form)->setUpperButton(text);
            return true;
        });

    RemoteCall::exportAs(NS_MODAL, "setLowerButton",
        [&store](int64_t id, std::string const& text) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::ModalForm>>(v);
            if (!form) return false;
            (*form)->setLowerButton(text);
            return true;
        });

    RemoteCall::exportAs(NS_MODAL, "sendTo",
        [&store](int64_t id, std::string const& playerName,
                 std::string const& cbNs, std::string const& cbFn) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::ModalForm>>(v);
            if (!form) return false;
            auto* player = getPlayer(playerName);
            if (!player) return false;

            std::string ns = cbNs, fn = cbFn;
            (*form)->sendTo(*player, [ns, fn](Player& p, ll::form::ModalFormResult result,
                                              ll::form::FormCancelReason reason) {
                if (ns.empty() || fn.empty()) return;
                if (!RemoteCall::hasFunc(ns, fn)) return;
                try {
                    int selection = -1;
                    if (!reason.has_value() && result.has_value()) {
                        selection = (result.value() == ll::form::ModalFormSelectedButton::Upper) ? 1 : 0;
                    }
                    RemoteCall::importAs<void(std::string const&, int)>(ns, fn)(p.getRealName(), selection);
                } catch (...) {}
            });
            return true;
        });

    RemoteCall::exportAs(NS_MODAL, "sendUpdate",
        [&store](int64_t id, std::string const& playerName,
                 std::string const& cbNs, std::string const& cbFn) -> bool {
            auto* v = store.get(id);
            if (!v) return false;
            auto* form = std::get_if<std::shared_ptr<ll::form::ModalForm>>(v);
            if (!form) return false;
            auto* player = getPlayer(playerName);
            if (!player) return false;

            std::string ns = cbNs, fn = cbFn;
            (*form)->sendUpdate(*player, [ns, fn](Player& p, ll::form::ModalFormResult result,
                                                  ll::form::FormCancelReason reason) {
                if (ns.empty() || fn.empty()) return;
                if (!RemoteCall::hasFunc(ns, fn)) return;
                try {
                    int selection = -1;
                    if (!reason.has_value() && result.has_value()) {
                        selection = (result.value() == ll::form::ModalFormSelectedButton::Upper) ? 1 : 0;
                    }
                    RemoteCall::importAs<void(std::string const&, int)>(ns, fn)(p.getRealName(), selection);
                } catch (...) {}
            });
            return true;
        });

    RemoteCall::exportAs(NS_MODAL, "destroy",
        [&store](int64_t id) -> bool {
            return store.remove(id);
        });
}

void DDUIExporter::exportInterceptor() {
    auto& interceptor = FormInterceptor::getInstance();

    static constexpr const char* NS_INTERCEPT = "DDUI_Intercept";

    RemoteCall::exportAs(NS_INTERCEPT, "sendIntercepted",
        [&interceptor](std::string const& playerName, std::string const& formJSON,
                       std::string const& cbNs, std::string const& cbFn) -> int64_t {
            uint32_t formId = interceptor.sendInterceptedForm(playerName, formJSON, cbNs, cbFn);
            if (formId == 0) return -1;
            return static_cast<int64_t>(formId);
        });

    RemoteCall::exportAs(NS_INTERCEPT, "updateIntercepted",
        [&interceptor](std::string const& playerName, int64_t formId,
                       std::string const& newFormJSON) -> bool {
            return interceptor.updateFormJSON(playerName, static_cast<uint32_t>(formId), newFormJSON);
        });

    RemoteCall::exportAs(NS_INTERCEPT, "closeIntercepted",
        [&interceptor](std::string const& playerName, int64_t formId) -> bool {
            return interceptor.closeForm(playerName, static_cast<uint32_t>(formId));
        });

    RemoteCall::exportAs(NS_INTERCEPT, "closeAllIntercepted",
        [&interceptor](std::string const& playerName) -> bool {
            interceptor.closeAllForms(playerName);
            return true;
        });
}

void DDUIExporter::exportRawForms() {
    static constexpr const char* NS_RAW = "DDUI_Raw";

    RemoteCall::exportAs(NS_RAW, "sendRawTo",
        [](std::string const& playerName, std::string const& formJSON,
           std::string const& cbNs, std::string const& cbFn) -> bool {
            auto* player = getPlayer(playerName);
            if (!player) return false;

            std::string ns = cbNs, fn = cbFn;
            return ll::form::Form::sendRawTo(*player, formJSON,
                [ns, fn](Player& p, std::optional<std::string> response, ll::form::FormCancelReason reason) {
                    if (ns.empty() || fn.empty()) return;
                    if (!RemoteCall::hasFunc(ns, fn)) return;
                    try {
                        std::string resp;
                        if (reason.has_value() || !response.has_value()) {
                            resp = "";
                        } else {
                            resp = response.value();
                        }
                        RemoteCall::importAs<void(std::string const&, std::string const&)>(ns, fn)(
                            p.getRealName(), resp);
                    } catch (...) {}
                });
        });

    RemoteCall::exportAs(NS_RAW, "sendRawUpdate",
        [](std::string const& playerName, std::string const& formJSON,
           std::string const& cbNs, std::string const& cbFn) -> bool {
            auto* player = getPlayer(playerName);
            if (!player) return false;

            std::string ns = cbNs, fn = cbFn;
            return ll::form::Form::sendRawUpdate(*player, formJSON,
                [ns, fn](Player& p, std::optional<std::string> response, ll::form::FormCancelReason reason) {
                    if (ns.empty() || fn.empty()) return;
                    if (!RemoteCall::hasFunc(ns, fn)) return;
                    try {
                        std::string resp;
                        if (reason.has_value() || !response.has_value()) {
                            resp = "";
                        } else {
                            resp = response.value();
                        }
                        RemoteCall::importAs<void(std::string const&, std::string const&)>(ns, fn)(
                            p.getRealName(), resp);
                    } catch (...) {}
                });
        });
}

}
