#pragma once


#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

//TODO:remove this as it is not necesarry
class filedata{
public:
	filedata();

	//setters
	void setInputPath(std::string_view inputPath);
	void setOutputName(std::string_view outputName);
	void setOutputPath(std::string_view outputPath);
	void setHash(std::string_view hash);
	//getters
	std::filesystem::path getInputPath() const;
	std::string getOutputName() const;
	std::filesystem::path getOutputPath() const;
	std::string getHash()const;
	//checks
	bool hasHash()const;

	bool operator==(const filedata& other) const;
	
	bool operator!=(const filedata& other) const;
private:
	std::filesystem::path inputPath;
	std::string outputName;
	std::optional<std::string> sha256sum;
	std::filesystem::path outputPath;//TODO:please transform this into std::optional for better error handling...
	//the function that is used for this is named generateOutputPath and it absolutely sucks 

};
