#include "compiler.h"
#include <boost/json/object.hpp>
#include <boost/json/parse.hpp>
#include <boost/json/value.hpp>
#include <fmt/base.h>
#include <optional>
#include <stdexcept>
#include <string>
#include <sstream>
#include <fstream>
#include <boost/json.hpp>
#include <filesystem>

namespace compilerClassBackend {
void flag::setWithJson(const std::string& flagCommand,const std::string& jsonString){
	boost::json::value rawJson=boost::json::parse(jsonString);
	if (!rawJson.is_object()){
		throw std::runtime_error("Json object was expected for configuration, got something else");
	}
	boost::json::object json=rawJson.as_object();
	this->flagCommand=flagCommand;
	if (!json.contains("args") || !json.at("args").is_object()){
		throw std::runtime_error("Json object was expected for the compiler flag arguments,got something else");
	}
	const boost::json::object& args=json.at("args").as_object();
	if (!args.contains("min") || !args.at("min").is_int64()){
		throw std::runtime_error("Int expected for arg minimum arg, got something else");
	}
	if (!args.contains("max") || !args.at("max").is_int64()){
		throw std::runtime_error("Int expected for arg maximum arg, got something else");
	}
	int minArg=args.at("min").as_int64();
	int maxArg=args.at("max").as_int64();
	if (minArg>maxArg){
		throw std::runtime_error("Minimum number of arguments cannot be higher than maximum");
	}
	this->setMinMaxArgs(minArg,maxArg);

	if (!json.contains("argumentFormat") || !json.at("argumentFormat").is_string()){
		throw std::runtime_error("String expected for argumentFormat, got something else");
	}
	std::string argumentFormat=json.at("argumentFormat").as_string().c_str();
	if (!(argumentFormat=="space" || argumentFormat=="equals" || argumentFormat=="colon" || argumentFormat=="attached")){
		throw std::runtime_error("argumentFormat format must be either equals, colon, attached or space, got:"+argumentFormat);
	}
	this->setArgFormat(argumentFormat);

	if (!json.contains("description") || !json.at("description").is_string()){
		throw std::runtime_error("String expected for description, got something else");
	}
	this->setDescription(json.at("description").as_string().c_str());

	if (!json.contains("job") || !json.at("job").is_string()){
		throw std::runtime_error("String expected for job, got something else");
	}
	this->setJob(json.at("job").as_string().c_str());

	if (!json.contains("stage")||!json.at("stage").is_string()){
		fmt::println("Flag with error:{}",flagCommand);
		throw std::runtime_error("String expected for state,got something else");
	}
	this->setStage(json.at("stage").as_string().c_str());
}

void flag::setMinMaxArgs(const int& minArg, const int& maxArg){
	this->minArg=minArg;
	this->maxArg=maxArg;
}

void flag::setFlagCommand(const std::string& flagCommand){this->flagCommand=std::string(flagCommand);}
void flag::setDescription(const std::string& description){this->description=std::string(description);}
void flag::setJob(const std::string& job){this->flagJob=std::string(job);}
void flag::setArgFormat(const std::string& argumentFormat){this->argumentFormat=std::string(argumentFormat);}
void flag::setStage(const std::string& stage){this->stage=std::string(stage);}

std::string flag::getStage() const {return this->stage.c_str();}
std::string flag::getArgFormat() const {return this->argumentFormat.c_str();}
std::string flag::getFlagCommand() const {return this->flagCommand.c_str();}
std::string flag::getJob() const {return this->flagJob.c_str();}
int flag::getMinArg()const{return this->minArg;}
int flag::getMaxArg()const{return this->maxArg;}
std::optional<std::string> flag::getDescription()const{return this->description;}


std::string compilerBase::getStageOfFlag(const std::string& flagCommand){
	auto it=this->flagsAvailable.find(flagCommand);
	if (it==this->flagsAvailable.end()){
		fmt::println("{}",flagCommand);
		throw std::runtime_error("Tried to search for a flag that doesnt exist");
	}
	return it->second.getStage();
}

std::string compilerBase::getStageOfFlagByJob(const std::string& flagJob){
	auto it=this->jobToFlagCommand.find(flagJob);
	if (it==this->jobToFlagCommand.end()){
		throw std::runtime_error("Tried to search for a flag that doesnt exist");
	}
	return getStageOfFlag(it->second);
}

void compilerBase::loadConfig(const std::string& filePathString){
	this->loadJsonFromFile(filePathString);
}

void compilerBase::loadJson(const std::string& compilerData){
	this->compilerData=compilerData;
	buildPrivateVars();
}

bool compilerBase::canDoMultipleObjectFiles()const{
	return this->multipleObjectFiles;
}
bool compilerBase::canDoMultipleSourceFiles()const{
	return this->mutipleSourceFiles;
}
void compilerBase::loadJsonFromFile(const std::string& filePathString){
	std::filesystem::path fPath=std::filesystem::path(filePathString);
	
	if(!std::filesystem::exists(fPath)){
		throw std::runtime_error("Json file for compiler not found");
	}
	
	std::ifstream jsonFileInput(fPath.string());//im using the path to make it cross platform because if the user inputs c:/something
	//std::fs will turn it into C:\something which is the correct way
	if (!jsonFileInput){
		throw std::runtime_error("Couldnt open file for compiler Json named:"+filePathString);
	}
	
	std::stringstream buffer;
	buffer<<jsonFileInput.rdbuf();
	
	loadJson(buffer.str());
}

void compilerBase::buildPrivateVars(){
	boost::json::value compilerDataJson=boost::json::parse(this->compilerData);

	if (!compilerDataJson.is_object()){
		throw std::runtime_error("Json object expected for compiler, got something else.");
	}
	boost::json::object mainObj=compilerDataJson.as_object();
	if (!mainObj["compilerCommand"].is_string()){
		throw std::runtime_error("Json string expected for compilerCommand, got something else");
	}
	if (!mainObj["multipleSourceFiles"].is_bool()){
		throw std::runtime_error("Json bool expected for multipleSourceVariables, got something else");
	}
	if (!mainObj["multipleObjectFiles"].is_bool()){
		throw std::runtime_error("Json bool expected for multipleObjectVariables, got something else");
	}
	if (!mainObj["flagsAvailable"].is_object()){
		throw std::runtime_error("Json object expected for flagsAvailable, got something else");
	}
	this->compilerCommand=mainObj["compilerCommand"].as_string();
	this->multipleObjectFiles=mainObj["multipleObjectFiles"].as_bool();
	this->mutipleSourceFiles=mainObj["multipleSourceFiles"].as_bool();
	boost::json::object flagsAvailableJson = mainObj["flagsAvailable"].as_object();
	for (auto& [key, value] : flagsAvailableJson) {
		if (!value.is_object()) {
			throw std::runtime_error("Json object was expected for the compiler flag arguments, got something else");
		}

		flag flagConstruct;
		flagConstruct.setWithJson(key,boost::json::serialize(value.as_object()));
		flagConstruct.setFlagCommand(key);

		this->jobToFlagCommand[flagConstruct.getJob()]=key;
		this->flagsAvailable.emplace(key,std::move(flagConstruct));
	}
}

std::string compilerClassBackend::compilerConfig::getStageOfFlag(const std::string& flagCommand){
	return this->baseReference->getStageOfFlag(flagCommand);
}
std::string compilerClassBackend::compilerConfig::getStageOfFlagByJob(const std::string& flagJob){
	return this->baseReference->getStageOfFlagByJob(flagJob);
}
void compilerClassBackend::compilerConfig::setCompilerBase(compilerClassBackend::compilerBase& base){
	this->baseReference=&base;
}
void compilerClassBackend::compilerConfig::checkBasePtr(){
	if (!this->baseReference){
		throw std::runtime_error("Attempted to use basePtr without setting it in compilerConfig");
	}
}
std::vector<std::string> compilerConfig::getFlags()const{
	return this->flagsAndArgs;
}

std::unordered_map<std::string, std::string>& compilerBase::getJobToFlagCommand(){
	return this->jobToFlagCommand;
}
}

void compilerClassBackend::compilerConfig::addFile(const std::filesystem::path& filePath){
	this->flagsAndArgs.push_back(filePath);
}
