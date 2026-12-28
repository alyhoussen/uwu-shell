#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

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
      }else if(std::find(executable.begin(), executable.end(), cmd) != executable.end()){
        std::cout << cmd << " is an executable" << std::endl;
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
