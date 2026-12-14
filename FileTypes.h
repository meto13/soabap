#pragma once
#include <iostream>
#include <map>

// Supported file types. When adding a new type, add a corresponding
// entry in the extensionToType-map.
enum class FileTypes {
    report,
    abap_class,
    func_module,
    func_pool,
    interface,
    generic_source // has no restrictions (such as how classes can only be written in class-files)
};

// https://github.com/SAP/abap-file-formats/tree/main/file-formats
// Not all types are supported. There is also no gurantee that these extensions
// are 100% the same as repo-objects or abapgit-files. 
const std::map<std::string, FileTypes> extensionToType = {
    {".prog.abap", FileTypes::report},
    {".clas.abap", FileTypes::abap_class},
    {".intf.abap", FileTypes::interface},
    {".fugr.abap", FileTypes::func_pool},
    {".func.abap", FileTypes::func_module},
    {".gsrc.abap", FileTypes::generic_source}
};
