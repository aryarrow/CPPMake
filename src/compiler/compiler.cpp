#pragma once
#include <boost/process.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/process/v2/process.hpp>
#include <iostream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <fmt/ranges.h>
#include <fmt/base.h>
#include <vector>
#ifdef CPPMake_impl
#include "compilerbackend.cpp"
#else
#include "compiler.h"
#endif
compiler::compiler(const std::string& compilerBaseFilePath){
	this->loadJsonFromFile(compilerBaseFilePath);
}

bool compiler::needsRecompilation(){
	return true;
}

void compiler::compile(const compilerClassBackend::compilerConfig& conf){
	if (!needsRecompilation()){
		return;
	}
	namespace bp=boost::process::v2;
	auto compiler=bp::environment::find_executable(this->compilerCommand);
	if (compiler.empty()){
		throw std::runtime_error(this->compilerCommand+" was not found in your PATH env variable");
	}
	fmt::println("Command ran:{} {}",this->compilerCommand,conf.getFlags());
	
	boost::asio::io_context ctx;

	boost::process::v2::process proc(
		ctx,
		compiler,
		conf.getFlags()
	);
	int exit_code=proc.wait();
	
}

