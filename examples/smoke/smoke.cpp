#include "../../tests/common/Api.h"
#include <iostream>
int main(int argc,char** argv){
 if(argc!=2){std::cerr<<"Usage: dal_smoke <library path>\n";return 2;}
 dal::Library lib;std::string error;
 if(!lib.load(std::filesystem::u8path(argv[1]),error)){std::cerr<<error<<'\n';return 1;}
 std::cout<<"Loaded; HasError: "<<lib.HasError()<<'\n';
 if (lib.HasError()) {
    char message[65536] = {};

    if (lib.GetLastErrorString(message)) {
        std::cout << "Error: " << message << '\n';
    }
}
}
