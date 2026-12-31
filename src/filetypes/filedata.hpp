#include <filesystem>
#include <stdexcept>
#include <string>
#include <string_view>
#include "filedata.h"

bool filedata::hasHash()const{
	return this->sha256sum.has_value();
}

void filedata::setHash(std::string_view hash){
	this->sha256sum=hash;
}

std::string filedata::getHash()const{
	if(!this->hasHash()){
		throw std::logic_error("Attempted to acess non set hash");
	}
	return this->sha256sum.value();
}

filedata::filedata(){}
void filedata::setInputPath(std::string_view inputPath){
	this->inputPath=inputPath;
}
void filedata::setOutputPath(std::string_view outputPath){
	this->outputPath=outputPath;
}
void filedata::setOutputName(std::string_view outputName){
	this->outputName=outputName;
}

std::filesystem::path filedata::getInputPath()const{
	return this->inputPath;
}

std::filesystem::path filedata::getOutputPath()const{
	return this->outputPath;
}

std::string filedata::getOutputName()const{
	return this->outputName;
}

//i dont think theres anything other to do here
bool filedata::operator==(const filedata& other) const {
	if(other.inputPath!=this->inputPath){
		return false;
	}
	if(other.outputName!=this->outputName){
		return false;
	}
	if(other.outputPath!=this->outputPath){
		return false;
	}
	return true;
}

bool filedata::operator!=(const filedata& other) const {
	if (*this==other){
		return false;
	}
	return true;
}
