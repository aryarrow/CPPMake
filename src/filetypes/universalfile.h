#pragma once
#include "./filedata.h"
#include "../compiler/compiler.h"

#include <filesystem>
#include <memory>
#include <string>
#include <deque>

#include <boost/json/value.hpp>
#include <boost/json/value_to.hpp>
#include <boost/json.hpp>

#ifdef CPPMake_impl
#include "./filedata.hpp"
#include "../compiler/compiler.cpp"
#endif
//i would love if i can make some of the variables private inside of the File class 
//TODO:make some setters and getters for some of the variables inside the File class, then put them in private:
class File{
public:
	enum class FileType{
		Executable,
		Object,
		Header,//preinstall/install feature only it doesnt compile anything
		Sharedlib
	};
	FileType type;
	filedata data;
	std::string sha256sum;
	std::deque<std::shared_ptr<File>> dependencies;
	std::shared_ptr<File> selfDependency;
	
	void addDependency(const File& file);

	File(std::filesystem::path inputPath,std::string outputName,FileType fType);
	//File(boost::json::value fileJson);


	template<class... t> void addFlagByJob(const std::string& job, t&&... args);
	template<class... t> void addFlag(const std::string& job, t&&... args);

	void addLibrary(const std::string& library);
	void addLibraryDirectory(const std::filesystem::path& library);
	void addIncludeDirectory(const std::filesystem::path& path);

	bool operator==(const File& other) const;
	bool operator!=(const File& other) const;
	
	void generate_output_path();
	
	boost::json::value json() const;//File.json();
	std::string fileTypeStr() const;
	compilerClassBackend::compilerConfig getCompilerConfig() const;
	
	friend class project;
	friend class compiler;

	private:
	void generate_self_dependency();
	compilerClassBackend::compilerConfig config;
	bool isReadyForCompilation=false;
	bool hasBeenCompiled=false;

	protected://Please treat this protected as if it's regular frontend
	void addFile(const std::filesystem::path& filePath);
	void makeSureIsReadyForCompilation();//basically this adds the file and the -o outputpath flag
	void makeSureIsReadyForLink();//basically this adds the file and the -o outputpath flag
	void makeSureOutputPathIsOkay();//this creates the output directory if it doesnt exist and will delete the file that exists there in case there is
	bool compiled();
	void wasCompiled();
};
#include "universalfile.tpp"
