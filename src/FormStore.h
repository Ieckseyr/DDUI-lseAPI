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

/**
 * 表单类型
 */
enum class FormKind : int {
    Simple = 0, // ActionForm / 按钮菜单
    Custom = 1, // ModalForm / 输入表单
    Modal  = 2  // MessageBox / 双键对话
};

using FormVariant = std::variant<
    std::shared_ptr<ll::form::SimpleForm>,
    std::shared_ptr<ll::form::CustomForm>,
    std::shared_ptr<ll::form::ModalForm>
>;

/**
 * FormStore - 管理所有活跃表单实例
 *
 * 通过 int64 ID 暴露给 LSE，LSE 通过 ID 链式添加控件，最后 show。
 * 支持 sendUpdate 实现 DDUI 的动态刷新。
 */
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

} // namespace ddui_export
