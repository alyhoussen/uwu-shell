#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <sstream>
#include <unistd.h>

namespace fs = std::filesystem;

int has_exec_perm(fs::path full_path){
  return 
        std::filesystem::is_regular_file(full_path) &&
        (access(full_path.c_str(), X_OK) == 0);
}

bool is_executable(std::string cmd, std::vector<std::string> paths){
  std::string executable_file = "unknown";
  for(std::string path: paths){
    try{
      for (const auto & entry : fs::directory_iterator(path)){
        std::string str_path = entry.path();
        std::string cmd_ext = "/"+cmd;
        if((str_path.find(cmd_ext)+cmd_ext.size()-1) == str_path.size() - 1){
          if(has_exec_perm(str_path)){
            executable_file = str_path;
            std::cout << cmd << " is " << executable_file << std::endl;
            return true;
          }
        }
      }

    }catch(std::exception& e){
      continue;
    }
  }

  return false;
}

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf; 
  std::string command;
  int exit = 0;
  std::unordered_map<std::string, std::vector<std::string>> type_map = {
    {"builtin", {"exit", "echo"}},
    {"executable", {}}
  };
  const std::string env = std::getenv("PATH");
  std::vector<std::string> paths;
  std::stringstream ss(env);
  std::string path = "";

  while (std::getline(ss, path,':')){
    paths.push_back(path);
  }
  
  


  while (exit == 0){
    std::cout << "$ ";
    std::getline(std::cin, command);
    if(command == "exit"){
      exit = 1;
      break;
    }
    if(command.substr(0, 5) == "echo "){
      std::cout << command.substr(5) << std::endl;
      continue;
    }
    if(command.substr(0,5) == "type "){
      std::string cmd = command.substr(5);
      std::vector<std::string> builtin = type_map["builtin"];
      std::vector<std::string> executable = type_map["executable"];
      if(std::find(builtin.begin(), builtin.end(), cmd) != builtin.end()) {
        std::cout << cmd << " is a shell builtin" << std::endl;
      }else if(is_executable(cmd, paths)){
        
      }else{
        std::cout << cmd << ": not found" << std::endl ;
      }
      continue;
    }else
    {
      std::cout << command << ": command not found" << std::endl;
    }

  }
}
