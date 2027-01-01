#pragma once
#include "universalfile.h"
#include <filesystem>
#include <fmt/base.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "../commondata.hpp"
#include "sha256.hpp"
#include "../variables.h"
//Thankfully i only use sha256.hpp in the implementation and i dont have to create a .h file for it too :D

void File::generate_self_dependency(){//TODO:snake case in the big 26? change this to camel case
	if (this->type==File::FileType::Object){
		return;
	}
	std::shared_ptr<File> selfObject;

	selfObject=std::make_shared<File>(
		this->data.inputPath,this->data.outputName+".o",File::FileType::Object
	);

	if (this->type==File::FileType::Sharedlib){
		selfObject->addFlagByJob("fPIC");	
	}

	selfObject->addFlagByJob("object");
	this->selfDependency=std::move(selfObject);
}

void File::addDependency(const File& file){
	File filecpy=file;
	if(filecpy.type!=File::FileType::Object){
		throw std::logic_error("Attempted to append a non object as a dependency in file:"+this->data.inputPath.string());
	}
	if (this->type==File::FileType::Sharedlib){
		filecpy.addFlagByJob("fPIC");
	}
	dependencies.push_back(std::make_shared<File>(std::move(filecpy)));
}


File::File(std::filesystem::path inputPath, std::string outputName,FileType fType){
	type=fType;
	data.inputPath=inputPath;
	data.outputName=outputName;
	
	this->config.setCompilerBase(globalVariables.getCompilerBaseRef());
	//TODO:inside a protected: add this contructor without the automatic SHA256
	SHA256::SHA256 hasher;
	sha256sum=hasher.SHA256_file(data.inputPath);
	generate_output_path();
	generate_self_dependency();	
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
	if (this->sha256sum!=other.sha256sum) {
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
	std::string fileName=this->data.inputPath.string();

	boost::json::object returnValue;
	returnValue[fileName]=boost::json::object();
	
	boost::json::object& subJsonFile=returnValue[fileName].as_object();
	subJsonFile["inputPath"]=this->data.inputPath.string();
	subJsonFile["outputName"]=this->data.outputName;

	subJsonFile["sha256sum"]=this->sha256sum;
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
void File::generate_output_path(){
	namespace fs=std::filesystem;
	switch (this->type) {
		case FileType::Executable:
			data.outputPath=fs::path(compilerVariables::buildDir)/"bin"/data.outputName;
		break;
		case FileType::Object:
			data.outputPath=fs::path(compilerVariables::buildDir)/"obj"/data.outputName;
		break;
		case FileType::Header:
			data.outputPath=fs::path(compilerVariables::buildDir)/ //./build
				"preinstall"/ //preintall
				"include"/ //include
				data.outputName; // mylib/something.h
		break;
		case FileType::Sharedlib:
			data.outputPath=fs::path(compilerVariables::buildDir)/
				"lib"/
				data.outputName;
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
	if (this->type==File::FileType::Object){
		this->config.addFlagByJob(globalVariables.getFlagJobName("object"));
	}
	this->config.addFile(this->data.inputPath.string());
	this->config.addFlagByJob("output",this->data.outputPath.string());
	checkForDirectory(this->data.outputPath.parent_path());
}

void File::makeSureIsReadyForLink(){
	if (this->isReadyForCompilation){
		return;
	}
	for (auto& i:this->dependencies){
		std::filesystem::path pth=i->data.outputPath;
		if (!std::filesystem::exists(pth)){
			throw std::runtime_error(
				"LINKER ERROR:File "+pth.string()+" doesnt exist. (File attempted to compile: "
				+this->data.inputPath.string()+")"
			);
		}
		this->addFile(pth.string());
	}
	this->addFlagByJob("output",this->data.outputPath);
	if (this->type==File::FileType::Object){
		return;
	} else if (this->type==File::FileType::Sharedlib){
		this->addFlagByJob(globalVariables.getFlagJobName("sharedlib"));
	}
	this->addFile(this->selfDependency->data.outputPath.string());
	checkForDirectory(this->data.outputPath.parent_path());
}


bool File::compiled(){
	return this->hasBeenCompiled;
}

void File::wasCompiled(){
	this->hasBeenCompiled=true;
}
