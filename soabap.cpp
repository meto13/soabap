#include <iostream>
#include <map>
#include <filesystem>

int main(int argc, char* argv[])
{
    /*
    * Metadata, ABAP coding, and translation files are stored in UFT - 8 with leading
    * Byte-order-mark (xEF BB BF), linefeed (x0A) as end-of-line character and a final newline character. 
    * Indentation is set to 2 and uses spaces, not tabs. See .editorconfig for details.
    * Source: https://docs.abapgit.org/development-guide/serializers/file-formats.html#codepage-eol-eof-indentation
    * maybe important for later
    */

    // Supported file types. When adding a new type, add a corresponding
    // entry in the extensionToType-map.
    enum class FileTypes 
    {
        report,
        abap_class,
        func_module,
        func_pool,
        interface,
        generic_source // has no restrictions (such as how classes can only be written in .clas-files)
    };

    // https://github.com/SAP/abap-file-formats/tree/main/file-formats
    // Not all types are supported. There is also no gurantee that these extensions
    // are 100% the same as repo-objects or abapgit-files. 
    std::map<std::string, FileTypes> extensionToType =
    {
        {".prog.abap", FileTypes::report},
        {".clas.abap", FileTypes::abap_class},
        {".intf.abap", FileTypes::interface},
        {".fugr.abap", FileTypes::func_pool},
        {".func.abap", FileTypes::func_module},
        {".gsrc_abap", FileTypes::generic_source}
    };
    
    // leave when no file-argument is given
    if (argc < 2)
    {
        std::cout << "No file given. Exiting..." << std::endl;
        exit(0);
    }

    FileTypes currentFileType;

    std::filesystem::path file(argv[1]);

    std::string firstExt = file.stem().extension().string();
    std::string secondExt = file.extension().string();
    std::string wholeExt = firstExt + secondExt;
        
    try {
        currentFileType = extensionToType.at(wholeExt);
    }
    catch (std::out_of_range ex) {
        std::cerr << "File with extension " << wholeExt << " is not supported" << std::endl;
        exit(1);
    }

    
}
