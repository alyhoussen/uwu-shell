#include <iostream>
#include <string>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  
  std::string command;
  int exit = 0;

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
    std::cout << command << ": command not found" << std::endl;
  }
  
  


}
