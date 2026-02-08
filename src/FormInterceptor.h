#pragma once
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>

class Player;

namespace ddui_export {

class FormInterceptor {
public:
    struct InterceptedForm {
        uint32_t    formId;
        std::string playerName;
        std::string formJSON;
        std::string callbackNs;
        std::string callbackFn;
        bool        keepAlive;
    };

    static FormInterceptor& getInstance();

    uint32_t sendInterceptedForm(
        std::string const& playerName,
        std::string const& formJSON,
        std::string const& cbNs,
        std::string const& cbFn
    );

    bool updateFormJSON(std::string const& playerName, uint32_t formId, std::string const& newFormJSON);
    bool closeForm(std::string const& playerName, uint32_t formId);
    void closeAllForms(std::string const& playerName);

    static void installHook();
    static void uninstallHook();

private:
    FormInterceptor() = default;
    bool sendWithCallback(Player& player, uint32_t formId);

    std::unordered_map<uint32_t, InterceptedForm> mForms;
    uint32_t mNextFormId = 10000;
    std::mutex mMutex;
};

}
