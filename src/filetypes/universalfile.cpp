#pragma once
#include "universalfile.h"
#include <filesystem>
#include <fmt/base.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "sha256.hpp"
#include "../variables.h"
//Thankfully i only use sha256.hpp in the implementation and i dont have to create a .h file for it too :D

void File::generateSelfDependency(){
	if (this->type==FileType::Object){
		return;
	}
	std::shared_ptr<File> selfObject;

	selfObject=std::make_shared<File>(
		this->data.getInputPath().string(),this->data.getOutputName()+".o",FileType::Object
	);

	if (this->type==FileType::Sharedlib){
		selfObject->addFlagByJob("fPIC");	
	}

	selfObject->addFlagByJob("object");
	this->selfDependency=std::move(selfObject);
}

void File::addDependency(const File& file){
	File filecpy=file;
	if(filecpy.type!=FileType::Object){
		throw std::logic_error("Attempted to append a non object as a dependency in file:"+this->data.getInputPath().string());
	}
	if (this->type==FileType::Sharedlib){
		filecpy.addFlagByJob("fPIC");
	}
	dependencies.push_back(std::make_shared<File>(std::move(filecpy)));
}


File::File(std::filesystem::path inputPath, std::string outputName,FileType fType){
	type=fType;
	this->data.setInputPath(inputPath.string());
	this->data.setOutputName(outputName);
	//data.inputPath=inputPath;
	//data.outputName=outputName;
	
	this->config.setCompilerBase(globalVariables.getCompilerBaseRef());
	//TODO:remove this code, this code will need to be moved away from here this hashing mechanism will need it's own manager

	SHA256::SHA256 hasher;
	this->data.setHash(
		hasher.SHA256_file(data.getInputPath())
	);
	generateOutputPath();
	generateSelfDependency();	
}


void File::addLibrary(const std::string& library){
	this->addFlagByJob(globalVariables.getFlagJobName("library"), library);
}
void File::addLibraryDirectory(const std::filesystem::path& library){
	this->addFlagByJob(globalVariables.getFlagJobName("libraryDir"), library.string());
}
void File::addIncludeDirectory(const std::filesystem::path& path){
	this->addFlagByJob(globalVariables.getFlagJobName("includeDir"), path.string());
}

bool File::operator==(const File& other) const {
	if (other.type!=this->type){
		return false;
	}
	if (this->data!=other.data){
		return false;
	}
	if (this->dependencies.size()!=other.dependencies.size()){
		return false;//this is not actually for comparison its for the for loop to not seg fault :D
	}
	//compare the hahses
	//
	//TODO:please dont forget to add a check here if the program even uses a hash or not
	if (this->data.getHash()!=other.data.getHash()) {
		return false;
	}
	//compare the dependencies
	for (std::size_t i=0;i<this->dependencies.size();++i){
		if (*this->dependencies[i]!=*other.dependencies[i]){
			return false;
		}
	}
	return true;
}
bool File::operator!=(const File& other) const {
	if (!(*this==other)){
		return true;
	}
	return false;
}

boost::json::value File::json()const{
	//TODO:add compilerConfig to this .json() function
	std::string fileName=this->data.getInputPath().string();

	boost::json::object returnValue;
	returnValue[fileName]=boost::json::object();
	
	boost::json::object& subJsonFile=returnValue[fileName].as_object();
	subJsonFile["inputPath"]=this->data.getInputPath().string();
	subJsonFile["outputName"]=this->data.getOutputName();

	subJsonFile["sha256sum"]=this->data.getHash();
	subJsonFile["FileType"]=this->fileTypeStr();
	boost::json::array jsonDependencies;
	for (const auto& depends:dependencies){
		jsonDependencies.push_back(depends.get()->json());
	}
	subJsonFile["dependencies"]=std::move(jsonDependencies);
	return returnValue;
}
/*
 the return of this function will be 
 "fileName":{
	fileData.
 }
 * */
void File::generateOutputPath(){
	namespace fs=std::filesystem;
	switch (this->type) {
		case FileType::Executable:
			this->data.setOutputPath(
				(fs::path(globalVariables.getBuildDir())/"bin"/data.getOutputName()).string()
			);
			//data.outputPath=fs::path(compilerVariables::buildDir)/"bin"/data.outputName;
		break;
		case FileType::Object:
			this->data.setOutputPath(
				(fs::path(globalVariables.getBuildDir())/"obj"/data.getOutputName()).string()
			);
			//data.outputPath=fs::path(compilerVariables::buildDir)/"obj"/data.outputName;
		break;
		case FileType::Header:
			this->data.setOutputPath(
				(
					fs::path(globalVariables.getBuildDir())/"preinstall"/"include"/data.getOutputName()
				).string()
			);
			//data.outputPath=fs::path(compilerVariables::buildDir)/ //./build
			//	"preinstall"/ //preintall
			//	"include"/ //include
			//	data.outputName; // mylib/something.h
		break;
		case FileType::Sharedlib:
			this->data.setOutputPath(
				(
					fs::path(globalVariables.getBuildDir())/"lib"/this->data.getOutputName()
				).string()
			);
			//data.outputPath=fs::path(compilerVariables::buildDir)/
			//	"lib"/
			//	data.outputName;
		break;
	}
}
compilerClassBackend::compilerConfig File::getCompilerConfig()const{
	return this->config;
}



std::string File::fileTypeStr()const{
	switch(this->type){
		case FileType::Executable:
			return "Executable";
		break;
		case FileType::Object:
			return "Object";
		break;
		case FileType::Sharedlib:
			return "Sharedlib";
		break;
		case FileType::Header:
			return "Header";
		break;
	}
	return "";
}

void File::addFile(const std::filesystem::path& filePath){
	this->config.addFile(filePath);
}

static void checkForDirectory(const std::filesystem::path& outputPath){
	namespace fs=std::filesystem;
	if (!fs::exists(outputPath)) {
		fs::create_directories(outputPath);
	}
	if (!fs::is_directory(outputPath)){
		throw std::runtime_error("Path "+outputPath.string()+" is not a directory.");
	}
}

void File::makeSureIsReadyForCompilation(){
	if (this->isReadyForCompilation){
		return;
	}
	if (this->type==FileType::Object){
		this->config.addFlagByJob(globalVariables.getFlagJobName("object"));
	}
	this->config.addFile(this->data.getInputPath().string());
	this->config.addFlagByJob("output",this->data.getOutputPath().string());
	checkForDirectory(this->data.getOutputPath().parent_path());
}

void File::makeSureIsReadyForLink(){
	if (this->isReadyForCompilation){
		return;
	}
	for (auto& i:this->dependencies){
		std::filesystem::path pth=i->data.getOutputPath();
		if (!std::filesystem::exists(pth)){
			throw std::runtime_error(
				"LINKER ERROR:File "+pth.string()+" doesnt exist. (File attempted to compile: "
				+this->data.getInputPath().string()+")"
			);
		}
		this->addFile(pth.string());
	}
	this->addFlagByJob("output",this->data.getOutputPath());
	if (this->type==FileType::Object){
		return;
	} else if (this->type==FileType::Sharedlib){
		this->addFlagByJob(globalVariables.getFlagJobName("sharedlib"));
	}
	this->addFile(this->selfDependency->data.getOutputPath().string());
	checkForDirectory(this->data.getOutputPath().parent_path());
}


bool File::compiled(){
	return this->hasBeenCompiled;
}

void File::wasCompiled(){
	this->hasBeenCompiled=true;
}
