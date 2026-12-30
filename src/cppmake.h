#include <memory>
#include <string>
#include <vector>
#include "./filetypes/universalfile.h"
//#include "./lockfilemgr.h"
#include "./commondata.hpp"
#include "./compiler/compiler.h"
//BIG TODO:add the cache system back again
class project{
public:
	project();

	void addFile(const File& fileToAppend);//TODO:add checks here to see if the file is even valid or not
	void setCompiler(const compiler& comp);//this one is pretty straight forward
	

	void build();
	void preinstall();

private:
	compiler compil;
	std::vector<std::shared_ptr<File>> files;
	std::vector<std::weak_ptr<File>> compileQueue;

	void generateCompileQueue();

	void compileToObject(std::weak_ptr<File> fileToCompile);//this will compile the file as if its an object
	void compileTheQueue();
	void compileRec(std::weak_ptr<File> fileToCompile);//this will iteratre over the dependencies too
	void finishCompilation(std::weak_ptr<File> fileToCompile);
	void linkEverything();
	
	void copy_header_preinstall(std::shared_ptr<File> header);
	void copy_binary_preinstall(std::shared_ptr<File> binary);
	void copy_shared_preinstall(std::shared_ptr<File> shared);
	void compile_dependency_object_files(std::shared_ptr<File> executable);

	std::string quoted(const std::string& string_to_quote);
	std::string add_up_flags(std::shared_ptr<File> file);

};

void install();
