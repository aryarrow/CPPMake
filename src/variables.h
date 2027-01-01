#pragma once
#include "./compiler/compiler.h"
#include <filesystem>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
//TODO:split this, .h and .cpp files
class compilVariables{
public:	
	void setDefaultCompiler(const std::filesystem::path& jsonFilePath);
	void setDefaultCompiler(compilerClassBackend::compilerBase compilerbase);
	compilerClassBackend::compilerBase getCompilerBase();
	compilerClassBackend::compilerBase& getCompilerBaseRef();
	//universalfile.cpp setters
	std::string getFlagJobName(const std::string& flagName);
	void setFlagJobName(const std::string& flagName,const std::string& flagJobRenamed);
	friend class File;
protected:
	std::optional<compilerClassBackend::compilerBase> defaultCompiler;
	std::unordered_map<std::string, std::string> flagJobNames;
private:
	void attemptOptionalEdit(std::optional<std::string>& opt, std::string_view outputError);
	//we use this function when we attempt to edit an std::optional, these variables are supposed to be immutable so we only edit them once at runtime
};

std::string compilVariables::getFlagJobName(const std::string& flagName){
	auto it=this->flagJobNames.find(flagName);
	if (it==this->flagJobNames.end()){
		this->flagJobNames[flagName]=flagName;
		return flagName;
	}
	return it->second;	
}

void compilVariables::setFlagJobName(const std::string& flagName,const std::string& flagJobRenamed){
	auto it=this->flagJobNames.find(flagName);
	if (it!=this->flagJobNames.end()){
		throw std::logic_error("Attempted to modify a locked in flag");
	}
	this->flagJobNames[flagName]=flagJobRenamed;
}

void compilVariables::setDefaultCompiler(const std::filesystem::path& jsonFilePath){
	if (defaultCompiler.has_value()){
		throw std::runtime_error("compiler was set but tried to push another one");
	}
	defaultCompiler->loadJsonFromFile(jsonFilePath.string());
}
void compilVariables::setDefaultCompiler(compilerClassBackend::compilerBase compilerbase){
	defaultCompiler=compilerbase;
}
compilerClassBackend::compilerBase compilVariables::getCompilerBase(){
	if (!this->defaultCompiler.has_value()){
		throw std::runtime_error("The compiler base was not set before attempted use");
	}
	return this->defaultCompiler.value();
}
compilerClassBackend::compilerBase& compilVariables::getCompilerBaseRef(){
	if (!this->defaultCompiler.has_value()){
		throw std::runtime_error("The compiler base was not set before attempted use");
	}
	return this->defaultCompiler.value();
}
inline compilVariables globalVariables;
