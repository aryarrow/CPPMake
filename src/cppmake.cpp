#include "compiler/compiler.h"
#include "variables.h"
#include <deque>
#include <fmt/base.h>
#ifdef CPPMake_impl
#include "./filetypes/universalfile.cpp"
//#include "lockfilemgr.cpp"
#endif
//#include "lockfilemgr.h"
#include "cppmake.h"
#include "./filetypes/universalfile.h"
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <vector>

namespace {
	std::vector<std::weak_ptr<File>> getDependenciesRec(std::weak_ptr<File> fileToGetDeps){
		std::vector<std::weak_ptr<File>> deps;
		std::shared_ptr<File> fl=fileToGetDeps.lock();
		if (!fl){
			throw std::runtime_error("Pointer to fileToGetDeps is nullptr");
		}
		deps.emplace_back(fl->selfDependency);
		for (auto& i:fl->dependencies){
			deps.emplace_back(i);
		}
		return deps;
	}
}

project::project(){

}
//let's do this easy, preinstall step
/*
 what does it need to do? 
 this is it for now, i'll add dynamic library support
 cp ./build/bin/ *   ./build/preinstall/
 copy the header files to their outputPath
 * */
void project::preinstall(){
	for (const auto& file:files){
		switch (file->type) {
			case(FileType::Executable):
				copy_binary_preinstall(file);
			break;
			case(FileType::Object):
			//tf is bro trying to do this is a static linked object 
				throw std::logic_error("Preinstall:Passed an object file for preinstallation");
			break;
			case(FileType::Header):
				copy_header_preinstall(file);
			break;
			case(FileType::Sharedlib):
				copy_shared_preinstall(file);
			break;
			default:
				throw std::logic_error("Preinstall:Filetype was not implemented yet");
			break;
		}
	}
  
}

void project::copy_shared_preinstall(std::shared_ptr<File> shared){
	namespace fs=std::filesystem;
	if (shared->type!=FileType::Sharedlib){
		throw std::runtime_error("attemtped to copy non shared library to shared library:"+shared->data.getInputPath().string());
	}
	//buildDir/preinstall/lib/outputName
	fs::path libdir=fs::path(globalVariables.getBuildDir())/"preinstall"/"lib";
	fs::path outputShared=libdir/shared->data.getOutputName();
	fs::create_directories(libdir);

	fs::copy_file(shared->data.getOutputPath(),
			   outputShared,
			   fs::copy_options::overwrite_existing
	);
}

void project::copy_header_preinstall(std::shared_ptr<File> header){
	namespace fs=std::filesystem;
	if(header->type!=FileType::Header){
		throw std::runtime_error("attemtped to copy non header file to header preinstall:"+header->data.getInputPath().string());
	}

	//this one is a fun one beacuse outputPath is designed to be in preinstall
	fs::create_directories(header->data.getOutputPath().parent_path());
	fs::copy_file(header->data.getInputPath(),
			header->data.getOutputPath(),
			fs::copy_options::overwrite_existing
	);
	//yes it's that simple + copy_file has by default permissions of owner_read/write and read only for the rest :D 	
}

void project::copy_binary_preinstall(std::shared_ptr<File> binary){
	namespace fs=std::filesystem;//abusing this again
	if (binary->type!=FileType::Executable){
		throw std::runtime_error("attempted to copy non binary file to binaries preinstall:"+binary->data.getInputPath().string());
	}	
	fs::path buildDir=fs::path(globalVariables.getBuildDir());
	fs::create_directories(//this syntax is weird i know basically if i have weirddir/bin/main
		buildDir/"preinstall"/"bin"/
		fs::path(binary->data.getOutputName()).parent_path()
	);
	fs::copy_file(binary->data.getOutputPath(),
			buildDir/"preinstall"/"bin"/binary->data.getOutputName(),
			fs::copy_options::overwrite_existing
			);//pretty straight forward...cp ./build/bin/main ./build/preinstall/bin/
	fs::permissions(buildDir/"preinstall"/"bin"/binary->data.getOutputName(), //copy_file revokes execute permission for some reason
				fs::perms::owner_all |
				fs::perms::group_read |
				fs::perms::group_exec |
				fs::perms::others_read |
				fs::perms::others_exec
		);	
}	

std::string project::quoted(const std::string& string_to_quote){
	return "\""+string_to_quote+"\"";
}
void project::compileToObject(std::weak_ptr<File> fileToCompile){
	std::shared_ptr<File> fl=fileToCompile.lock();
	if (!fl){
		throw std::runtime_error("Tried to access an unexisting pointer");
	}
	compilerClassBackend::compilerConfig conf;
	if (fl->type==FileType::Object){
		fl->makeSureIsReadyForCompilation();
		conf=fl.get()->getCompilerConfig();
	} else {
		fl.get()->selfDependency.get()->makeSureIsReadyForCompilation();
		conf=fl.get()->selfDependency.get()->getCompilerConfig();
	}

	compil.compile(conf);
}

void project::finishCompilation(std::weak_ptr<File> fileToCompile){
	std::shared_ptr<File> fl=fileToCompile.lock();
	if (!fl){
		throw std::runtime_error("Tried to link a file but the pointer doesnt exist anymore");
	}

	fl->makeSureIsReadyForLink();

	auto conf=fl->getCompilerConfig();
	
	compil.compile(conf);
}

void project::compileRec(std::weak_ptr<File> fileToCompile){
	std::shared_ptr<File> fl=fileToCompile.lock();
	if (!fl){
		throw std::runtime_error("Tried to compile a file but the pointer doesnt exist anymore");
	}
	auto conf=fl->getCompilerConfig();
	auto confSelfDep=fl->selfDependency->getCompilerConfig();	
	for (auto& depends:fl->dependencies){
		if (depends->dependencies.empty()){
			compileToObject(depends);
		} else {
			compileRec(depends);//TODO:for this exact step i need that multithreading shi
		}
	}
	compileToObject(fl);
	finishCompilation(fl);
}
void project::addFile(const File& fileToAppend){
	this->files.push_back(std::make_shared<File>(fileToAppend));
}

void project::build(){
	this->compil=compiler(globalVariables.getCompilerBaseRef());
	this->compileTheQueue();
	this->linkEverything();
}
/*
void project::setCompiler(const compiler& compil){
	this->compil=compil;
}*/
void install() {//so straight forward it literally copies the preinstall directory :D
namespace fs = std::filesystem;
fs::path preinstall =
    fs::path(globalVariables.getBuildDir()) / "preinstall";
fs::path install =
    fs::path(globalVariables.getInstallDir());

fs::copy(
    preinstall,
    install,
    fs::copy_options::recursive
);
}

void project::generateCompileQueue(){
	if (!this->compileQueue.empty()) {
		throw std::runtime_error("generateCompileQueue was called twice");
	}
	for ( auto& i:this->files){
		if (!(i->type == FileType::Object || i->type == FileType::Header)){
			std::vector<std::weak_ptr<File>> tempvec=getDependenciesRec(i);
			this->compileQueue.reserve(this->compileQueue.size()+tempvec.size());
			compileQueue.append_range(tempvec);
		}
	}
}

void project::compileTheQueue(){
	this->generateCompileQueue();
	if (this->compileQueue.empty()) {
		return;
	}
	for (auto &i:this->compileQueue){
		std::shared_ptr<File> fl=i.lock();
		if (!fl){
			throw std::runtime_error("compileTheQueue:File is a nullptr");
		}
		this->compileToObject(i);
	}
}

void project::linkEverything(){
	for (auto& i:this->files){
		if (i->type!=FileType::Header && i->type!=FileType::Object){
			finishCompilation(i);
		}
	}
}
