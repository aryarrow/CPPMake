#pragma once
#include "./compiler.h"
#include <fmt/base.h>


template<class... t>void compilerClassBackend::compilerConfig::addFlagByJob(const std::string& flagJob, t&&... args){
	auto smh=this->baseReference->getJobToFlagCommand();
	auto it = smh.find(flagJob);
	if (it == smh.end()){
		throw std::runtime_error("Job not found in jobToFlagCommand: " + flagJob);
	}
	addFlag(it->second, std::forward<t>(args)...);
}

template <class... t> void compilerClassBackend::compilerConfig::addFlag(const std::string& flagCommand,t&&...args){
	checkBasePtr();
	static_assert((std::is_convertible_v<t, std::string> && ...),
			   "All arguments inside addFlag must be std::string compatible"
			   );//idk if using static_assert is a good idea here tbh
	if (this->baseReference->flagsAvailable.find(flagCommand)==this->baseReference->flagsAvailable.end()){
		throw std::runtime_error("compiler doesnt support the flag \""+flagCommand+"\"");
	}
	compilerClassBackend::flag& flag=this->baseReference->flagsAvailable[flagCommand];
	if (!(sizeof...(args)>=flag.getMinArg() && sizeof...(args)<=flag.getMaxArg())){
		throw std::runtime_error("The number of arguments passed wasnt in between the constraints of the flag:"+flagCommand);
		//flagCommand was added there so the user knows that if they added "-c" with 500 args it wouldnt work and this will tell them the flag 
		//that errored out
	}
	std::vector<std::string> rawArgs;
	std::string argFormat=this->baseReference->flagsAvailable[flagCommand].getArgFormat();
	if (argFormat=="attached"){
		((rawArgs.emplace_back(args)),...);
		std::string outflag=flagCommand;
		for (const auto& i:rawArgs){
			outflag+=i;
		}
		this->flagsAndArgs.push_back(outflag);
	} else if (argFormat=="space"){
		this->flagsAndArgs.emplace_back(flagCommand);
		((this->flagsAndArgs.emplace_back(args)),...);
	} else if (argFormat=="colon"){
		if constexpr (sizeof...(args)==2){
			auto tuple=std::forward_as_tuple(args...);
			std::string attachedArg=std::get<0>(tuple);
			std::string equalsArg=std::get<1>(tuple);
			std::string outflag=flagCommand+attachedArg+":"+equalsArg;
		} else {
			//outflag=& flagComman+"="+all args
			std::string outflag=flagCommand+":";
			auto lambdafunc = [outflag](const std::string& addition)mutable{
				outflag+=addition;
			};
			if constexpr (sizeof...(args)>2){
                //the only vibecoded part as i didnt know how to iterate over the args
                auto tuple = std::forward_as_tuple(args...);

                std::string outflag = flagCommand + ":";
                outflag += std::get<0>(tuple);

                this->flagsAndArgs.push_back(outflag);

                [&]<std::size_t... I>(std::index_sequence<I...>) {
                    (this->flagsAndArgs.emplace_back(std::get<I + 1>(tuple)), ...);
                }(std::make_index_sequence<sizeof...(args) - 1>{});
			} else {
				(lambdafunc(args),...);
				this->flagsAndArgs.push_back(outflag);
			}
		}
	} else if (argFormat=="equals") {
		if constexpr (sizeof...(args)==1){
			auto tuple=std::forward_as_tuple(args...);
			std::string attachedArg=std::get<0>(tuple);
			std::string outflag=flagCommand+"="+attachedArg;
			this->flagsAndArgs.push_back(outflag);
		} else if constexpr (sizeof...(args)==2){
			auto tuple=std::forward_as_tuple(args...);
			std::string attachedArg=std::get<0>(tuple);
			std::string equalsArg=std::get<1>(tuple);
			std::string outflag=flagCommand+attachedArg+"="+equalsArg;
			this->flagsAndArgs.push_back(outflag);
		} else {
			fmt::println("Second used");
			//outflag=& flagComman+"="+all args
			std::string outflag=flagCommand+"=";
			auto lambdafunc = [outflag](const std::string& addition)mutable{
				outflag+=addition;
			};
			if constexpr (sizeof...(args)>2){
                //the only vibecoded part as i didnt know how to iterate over the args
                auto tuple = std::forward_as_tuple(args...);

                std::string outflag = flagCommand + "=";
                outflag += std::get<0>(tuple);

                this->flagsAndArgs.push_back(outflag);

                [&]<std::size_t... I>(std::index_sequence<I...>) {
                    (this->flagsAndArgs.emplace_back(std::get<I + 1>(tuple)), ...);
                }(std::make_index_sequence<sizeof...(args) - 1>{});
			}
		}
	} else {
		throw std::runtime_error("The argument format wasnt implemented inside compler addFlag function");
	}
}