#pragma once

namespace ddui_export {

class DDUIExporter {
public:
    static void exportAll();
private:
    static void exportSimpleForm();
    static void exportCustomForm();
    static void exportModalForm();
    static void exportInterceptor();
    static void exportRawForms();
};

}
