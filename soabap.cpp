#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <sstream>
#include <filesystem>
#include "FileTypes.h"
#include "Tokenizer.h"
#include "Common.h"
#include "Logger.h"

int main(int argc, char* argv[]) {
    /*
    * Metadata, ABAP coding, and translation files are stored in UFT - 8 with leading
    * Byte-order-mark (xEF BB BF), linefeed (x0A) as end-of-line character and a final newline character. 
    * Indentation is set to 2 and uses spaces, not tabs. See .editorconfig for details.
    * Source: https://docs.abapgit.org/development-guide/serializers/file-formats.html#codepage-eol-eof-indentation
    * maybe important for later
    */
    
    // leave when no file-argument is given
    if (argc < 2) {
        std::cout << "No file given. Exiting..." << std::endl;
        exit(int(ExitCodes::no_error));
    }

    std::ifstream fileStream(argv[1]);
    std::string fileContents;

    FileTypes currentFileType;

    std::filesystem::path executeableFile(argv[1]);
    
    // Exit early if the file does not exist and/or could not be opened
    if (!fileStream.is_open()) {
        std::cerr << "File " << executeableFile << " could not be opened. Does it exist?" << std::endl;
        exit(int(ExitCodes::file_error));
    } else {
        std::string firstExt = executeableFile.stem().extension().string();
        std::string secondExt = executeableFile.extension().string();
        std::string wholeExt = firstExt + secondExt;
        
        try {
            currentFileType = extensionToType.at(wholeExt);
        }
        // Exit early if file extension is not supported
        catch (std::out_of_range ex) {
            std::cerr << "File with extension " << wholeExt << " is not supported" << std::endl;
            exit(int(ExitCodes::file_error));
        }
    }

    // read file into string
    std::stringstream buffer;
    buffer << fileStream.rdbuf();
    fileContents = buffer.str();

    LoggerSOABAP log;
    log.addMessage({LogEntryType::INFORMATION, "THIS IS A TEST MESSAGE", Stage::TOKENIZER, __FILE__, __LINE__});
    log.printAll();

    std::string_view sourceView = fileContents;
    
    Tokenizer tokenizer(sourceView);

    tokenizer.scan();
    tokenizer.outputTokens(); // scheint nur die erste zeile zu macjhen aber ka ich muss jz pennen
}
