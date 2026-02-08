#include "FormStore.h"

namespace ddui_export {

FormStore& FormStore::getInstance() {
    static FormStore instance;
    return instance;
}

int64_t FormStore::createSimple(std::string const& title) {
    std::lock_guard lock(mMutex);
    auto form = std::make_shared<ll::form::SimpleForm>(title);
    int64_t id = mNextId++;
    mForms[id] = std::move(form);
    return id;
}

int64_t FormStore::createCustom(std::string const& title) {
    std::lock_guard lock(mMutex);
    auto form = std::make_shared<ll::form::CustomForm>(title);
    int64_t id = mNextId++;
    mForms[id] = std::move(form);
    return id;
}

int64_t FormStore::createModal(std::string const& title, std::string const& content,
                               std::string const& btn1, std::string const& btn2) {
    std::lock_guard lock(mMutex);
    auto form = std::make_shared<ll::form::ModalForm>(title, content, btn1, btn2);
    int64_t id = mNextId++;
    mForms[id] = std::move(form);
    return id;
}

FormVariant* FormStore::get(int64_t id) {
    auto it = mForms.find(id);
    return it != mForms.end() ? &it->second : nullptr;
}

bool FormStore::remove(int64_t id) {
    std::lock_guard lock(mMutex);
    return mForms.erase(id) > 0;
}

void FormStore::clear() {
    std::lock_guard lock(mMutex);
    mForms.clear();
}

} // namespace ddui_export
