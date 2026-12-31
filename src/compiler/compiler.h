#pragma once
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>
#include <utility>
#include <filesystem>

namespace compilerClassBackend{
class flag {
public:
	flag(){}
	void setWithJson(const std::string& flagCommand,const std::string& json);

	//the set's 
	void setArgFormat(const std::string& argumentFormat);
	void setMinMaxArgs(const int& minArg,const int& maxArg);
	void setFlagCommand(const std::string& flagCommand);
	void setDescription(const std::string& description);
	void setJob(const std::string& job);
	void setStage(const std::string& stage);
	//the get vars
	std::string getStage()const;
	std::string getArgFormat()const;
	std::string getFlagCommand()const;
	std::string getJob()const;
	std::optional<std::string> getDescription()const;
	int getMinArg()const;
	int getMaxArg()const;

protected:
	std::string stage;//this will be compile, link, preprocessor...
	std::optional<std::string> description;
	std::string argumentFormat;
	int minArg,maxArg;
	std::string flagCommand;
	std::string flagJob;
};

class compilerBase {
public:
	friend class compilerConfig;
	compilerBase(){}
	void loadJson(const std::string& compilerData);
	void loadJsonFromFile(const std::string& filePathString);
	void loadConfig(const std::string& filePathString);
	//std::string getJson() const; TODO:change this to string instead of json and implement it in the cache system
	
	bool canDoMultipleSourceFiles() const;
	bool canDoMultipleObjectFiles() const;
	std::string getCompilerCommand() const;
	compilerClassBackend::flag operator[](std::string index) const;

	std::string getStageOfFlag(const std::string& flagCommand);
	std::string getStageOfFlagByJob(const std::string& flagJob);
	
	std::unordered_map<std::string, compilerClassBackend::flag>& getFlagsAvailable();//<flagCommand,flag>
	std::unordered_map<std::string, std::string>& getJobToFlagCommand();
protected:
	std::unordered_map<std::string, compilerClassBackend::flag> flagsAvailable;//<flagCommand,flag>
	std::unordered_map<std::string, std::string> jobToFlagCommand;
	//json powering everything
	std::string compilerData;//TODO:Change this to std::string

	//capabilities
	std::string compilerCommand;
	bool mutipleSourceFiles=false;
	bool multipleObjectFiles=false;

	void buildPrivateVars();//This will be called in loadJson to load the variables from Json to the variable names
};
class compilerConfig {
public:
	template<class... t>void addFlag(const std::string& flagCommand, t&&... args);
	template<class... t>void addFlagByJob(const std::string& flagJob, t&&... args);
	
	std::string getStageOfFlag(const std::string& flagCommand);
	std::string getStageOfFlagByJob(const std::string& flagJob);
	
	std::vector<std::string> getFlags()const;
	void setCompilerBase(compilerClassBackend::compilerBase& base);
	void addFile(const std::filesystem::path& filePath);
private:
	void checkBasePtr();//throws an error if compilerConfig is used without a base
	compilerClassBackend::compilerBase* baseReference=nullptr;
	std::vector<std::string> flagsAndArgs;
};
}//namespace end

class compiler:public compilerClassBackend::compilerBase{
public:
    compiler(const compilerClassBackend::compilerBase& base)
        : compilerClassBackend::compilerBase(base)
    {}
	compiler(const std::string& compilerBaseFilePath);
	compiler()=default;
	//so now we compile 
	void compile(const compilerClassBackend::compilerConfig& conf);
private:
	
	//for later to implement 
	bool needsRecompilation();//TODO:implement this function
	void getIncludes();//TODO:implement this function
};

#include "compilerbackend.tpp"
