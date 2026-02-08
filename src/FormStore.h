#pragma once
#include <cstdint>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <variant>

#include <ll/api/form/SimpleForm.h>
#include <ll/api/form/CustomForm.h>
#include <ll/api/form/ModalForm.h>

namespace ddui_export {

enum class FormKind : int {
    Simple = 0,
    Custom = 1,
    Modal  = 2
};

using FormVariant = std::variant<
    std::shared_ptr<ll::form::SimpleForm>,
    std::shared_ptr<ll::form::CustomForm>,
    std::shared_ptr<ll::form::ModalForm>
>;

class FormStore {
public:
    static FormStore& getInstance();

    int64_t createSimple(std::string const& title);
    int64_t createCustom(std::string const& title);
    int64_t createModal(std::string const& title, std::string const& content,
                        std::string const& btn1, std::string const& btn2);

    FormVariant* get(int64_t id);
    bool remove(int64_t id);
    void clear();

private:
    FormStore() = default;
    std::unordered_map<int64_t, FormVariant> mForms;
    int64_t mNextId = 1;
    std::mutex mMutex;
};

}
