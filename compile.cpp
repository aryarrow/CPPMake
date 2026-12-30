#include <cassert>
#include <iostream>
#include <filesystem>
#include <vector>
#ifndef CPPMake_impl
#define CPPMake_impl
#endif
#include "./src/cppmake.cpp"

void addAllHeaders(project& proj){

	//lets steal the headers
	std::vector<File> headers;
	namespace fs=std::filesystem;
	for (const auto& file:fs::recursive_directory_iterator{"./src"}){
		fs::path relativePath=file.path().lexically_relative("./src");
		std::string extension=relativePath.extension().string();
		if (extension==".h" || extension==".tpp"){
			File temporary(file.path().string(),relativePath.string(),File::FileType::Header);
			headers.push_back(temporary);
		}
	}
	for (auto const& i:headers){
		proj.addFile(i);
	}
	//this one doesnt have .h so he has to be implemented directly	
	File commondata("./src/commondata.hpp","commondata.hpp",File::FileType::Header);
	proj.addFile(commondata);
}

void makeCompilerConfig(project& proj){
	compiler cmp;
	cmp.loadConfig("./clangxx.json");
	globalVariables.setDefaultCompiler(cmp);

	proj.setCompiler(cmp);
}

void addSharedLib(project& proj){
	File cppmakeshared("./src/cppmake.cpp","libcppmake.so",File::FileType::Sharedlib);

}

void addLibs(File& file){
	std::vector<std::string> libs={
		"boost_filesystem",
		"boost_json",
		"boost_process",
		"fmt"
	};
	for (const auto& i:libs){
		file.addLibrary(i);
	}
}
int main(int argc, char* argv[]){


	project CPPMake;
	makeCompilerConfig(CPPMake);
	addAllHeaders(CPPMake);

	//okay now create the shared library
	File sharedlib("./src/cppmake.cpp","libcppmake.so",File::FileType::Sharedlib);
	sharedlib.addFlagByJob("define","CPPMake_impl");
	sharedlib.addFlagByJob("standard","c++26");
	addLibs(sharedlib);

	CPPMake.addFile(sharedlib);
	CPPMake.build();
	CPPMake.preinstall();
	return 0;
}

