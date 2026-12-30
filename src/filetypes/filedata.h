#pragma once


#include <filesystem>
#include <string>
#include <vector>

//TODO:remove this as it is not necesarry
class filedata{
public:
	std::filesystem::path inputPath;
	std::string outputName;
	std::filesystem::path outputPath;//TODO:please transform this into std::optional for better error handling...
	//the function that is used for this is named generateOutputPath and it absolutely sucks 

	bool operator==(const filedata& other) const;
	
	bool operator!=(const filedata& other) const;
};
