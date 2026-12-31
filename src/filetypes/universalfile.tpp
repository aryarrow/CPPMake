#pragma once
#include "universalfile.h"

//REMEMBER THIS FILE:when moving the filetype to filedata.

template<class... t>
void File::addFlagByJob(const std::string& job,t&&... args){
	config.addFlagByJob(job, std::forward<t>(args)...);
	if (this->type==FileType::Object){
		return;
	}
	if (config.getStageOfFlagByJob(job)!="link"){
		if (!this->selfDependency){
			throw std::runtime_error("Attempted to add flag to self dependency but coulnt.");
		}
		this->selfDependency->addFlagByJob(job, std::forward<t>(args)...); 
	}
}
template<class... t>
void File::addFlag(const std::string& flagCommand,t&&... args){
	config.addFlag(flagCommand, std::forward<t>(args)...);

	if (this->type==FileType::Object){
		return;
	}
	if (config.getStageOfFlag(flagCommand)!="link"){
		if (!this->selfDependency){
			throw std::runtime_error("Attempted to add flag to self dependency but coulnt.");
		}
		this->selfDependency->addFlag(flagCommand, std::forward<t>(args)...); 
	}
}
