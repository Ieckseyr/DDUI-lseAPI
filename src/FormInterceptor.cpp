#include "FormInterceptor.h"
#include "ModEntry.h"

#include <RemoteCallAPI.h>
#include <ll/api/form/FormBase.h>
#include <ll/api/service/Bedrock.h>
#include <mc/world/actor/player/Player.h>
#include <mc/world/level/Level.h>

namespace ddui_export {

FormInterceptor& FormInterceptor::getInstance() {
    static FormInterceptor instance;
    return instance;
}

bool FormInterceptor::sendWithCallback(Player& player, uint32_t formId) {
    std::string formJSON;
    std::string cbNs;
    std::string cbFn;
    std::string playerName;
    {
        std::lock_guard<std::mutex> lock(mMutex);
        auto it = mForms.find(formId);
        if (it == mForms.end()) return false;
        formJSON   = it->second.formJSON;
        cbNs       = it->second.callbackNs;
        cbFn       = it->second.callbackFn;
        playerName = it->second.playerName;
    }

    auto callback = [formId, cbNs, cbFn, playerName](
        Player& p,
        std::optional<std::string> response,
        ll::form::FormCancelReason cancelReason
    ) {
        auto& ic = FormInterceptor::getInstance();

        std::string responseStr;
        if (cancelReason.has_value() || !response.has_value()) {
            responseStr = "__canceled__";
        } else {
            responseStr = response.value();
            while (!responseStr.empty()
                && (responseStr.back() == '\n' || responseStr.back() == '\r')) {
                responseStr.pop_back();
            }
        }

        if (responseStr == "__canceled__") {
            {
                std::lock_guard<std::mutex> lock(ic.mMutex);
                ic.mForms.erase(formId);
            }
            if (!cbNs.empty() && !cbFn.empty() && RemoteCall::hasFunc(cbNs, cbFn)) {
                try {
                    RemoteCall::importAs<void(std::string const&, int64_t, std::string const&)>(
                        cbNs, cbFn
                    )(playerName, static_cast<int64_t>(formId), "__canceled__");
                } catch (...) {}
            }
            return;
        }

        if (!cbNs.empty() && !cbFn.empty() && RemoteCall::hasFunc(cbNs, cbFn)) {
            try {
                RemoteCall::importAs<void(std::string const&, int64_t, std::string const&)>(
                    cbNs, cbFn
                )(playerName, static_cast<int64_t>(formId), responseStr);
            } catch (...) {}
        }

        bool stillAlive = false;
        {
            std::lock_guard<std::mutex> lock(ic.mMutex);
            auto it = ic.mForms.find(formId);
            if (it != ic.mForms.end() && it->second.keepAlive) {
                stillAlive = true;
            }
        }

        if (stillAlive) {
            ic.sendWithCallback(p, formId);
        }
    };

    return ll::form::Form::sendRawTo(player, formJSON, std::move(callback));
}

uint32_t FormInterceptor::sendInterceptedForm(
    std::string const& playerName,
    std::string const& formJSON,
    std::string const& cbNs,
    std::string const& cbFn
) {
    auto level = ll::service::getLevel();
    if (!level) return 0;
    auto* player = level->getPlayer(playerName);
    if (!player) return 0;

    uint32_t fid;
    {
        std::lock_guard<std::mutex> lock(mMutex);
        fid = mNextFormId++;
        auto& form = mForms[fid];
        form.formId     = fid;
        form.playerName = playerName;
        form.formJSON   = formJSON;
        form.callbackNs = cbNs;
        form.callbackFn = cbFn;
        form.keepAlive  = true;
    }

    if (!sendWithCallback(*player, fid)) {
        std::lock_guard<std::mutex> lock(mMutex);
        mForms.erase(fid);
        return 0;
    }

    return fid;
}

bool FormInterceptor::updateFormJSON(
    std::string const& playerName,
    uint32_t formId,
    std::string const& newFormJSON
) {
    auto level = ll::service::getLevel();
    if (!level) return false;
    auto* player = level->getPlayer(playerName);
    if (!player) return false;

    std::string cbNs, cbFn;
    {
        std::lock_guard<std::mutex> lock(mMutex);
        auto it = mForms.find(formId);
        if (it == mForms.end() || !it->second.keepAlive) return false;
        it->second.formJSON = newFormJSON;
        cbNs = it->second.callbackNs;
        cbFn = it->second.callbackFn;
    }

    auto callback = [formId, cbNs, cbFn, playerName](
        Player& p,
        std::optional<std::string> response,
        ll::form::FormCancelReason cancelReason
    ) {
        auto& ic = FormInterceptor::getInstance();

        std::string responseStr;
        if (cancelReason.has_value() || !response.has_value()) {
            responseStr = "__canceled__";
        } else {
            responseStr = response.value();
            while (!responseStr.empty()
                && (responseStr.back() == '\n' || responseStr.back() == '\r')) {
                responseStr.pop_back();
            }
        }

        if (responseStr == "__canceled__") {
            {
                std::lock_guard<std::mutex> lock(ic.mMutex);
                ic.mForms.erase(formId);
            }
            if (!cbNs.empty() && !cbFn.empty() && RemoteCall::hasFunc(cbNs, cbFn)) {
                try {
                    RemoteCall::importAs<void(std::string const&, int64_t, std::string const&)>(
                        cbNs, cbFn
                    )(playerName, static_cast<int64_t>(formId), "__canceled__");
                } catch (...) {}
            }
            return;
        }

        if (!cbNs.empty() && !cbFn.empty() && RemoteCall::hasFunc(cbNs, cbFn)) {
            try {
                RemoteCall::importAs<void(std::string const&, int64_t, std::string const&)>(
                    cbNs, cbFn
                )(playerName, static_cast<int64_t>(formId), responseStr);
            } catch (...) {}
        }

        bool stillAlive = false;
        {
            std::lock_guard<std::mutex> lock(ic.mMutex);
            auto it = ic.mForms.find(formId);
            if (it != ic.mForms.end() && it->second.keepAlive) {
                stillAlive = true;
            }
        }

        if (stillAlive) {
            ic.sendWithCallback(p, formId);
        }
    };

    return ll::form::Form::sendRawUpdate(*player, newFormJSON, std::move(callback));
}

bool FormInterceptor::closeForm(std::string const& playerName, uint32_t formId) {
    std::lock_guard<std::mutex> lock(mMutex);
    auto it = mForms.find(formId);
    if (it == mForms.end()) return false;
    it->second.keepAlive = false;
    mForms.erase(it);
    return true;
}

void FormInterceptor::closeAllForms(std::string const& playerName) {
    std::lock_guard<std::mutex> lock(mMutex);
    for (auto it = mForms.begin(); it != mForms.end(); ) {
        if (it->second.playerName == playerName) {
            it = mForms.erase(it);
        } else {
            ++it;
        }
    }
}

void FormInterceptor::installHook() {}
void FormInterceptor::uninstallHook() {}

}
