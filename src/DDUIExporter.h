#pragma once

namespace ddui_export {

/**
 * DDUIExporter - 将 DDUI 表单功能导出给 LSE
 *
 * 命名空间:
 *   DDUI_Simple  - SimpleForm (ActionForm 按钮菜单)
 *   DDUI_Custom  - CustomForm (ModalForm 输入表单)
 *   DDUI_Modal   - ModalForm  (MessageBox 双键对话)
 */
class DDUIExporter {
public:
    static void exportAll();
private:
    static void exportSimpleForm();
    static void exportCustomForm();
    static void exportModalForm();
};

} // namespace ddui_export
