#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include "library.cpp"
#include <vector>

int main()
{
    std::string file_name;
    std::cout << "Input file: ";
    std::getline(std::cin, file_name);

    std::ifstream input_file("tst");

    if (not input_file){
        std::cout << "Error: input file cannot be opened" << std::endl;
        return 1;
    }else{

        std::string row ;
        const char divider = ';';
        std::string::size_type info_start;
        std::string::size_type info_end;
        const std::vector<std::string> info_types = {"Library","Author",
                                                 "Book"};
        //reservation amount is added in the end.
        std::string info;

        while(std::getline(input_file,row)){

            info_start = 0;

            for(std::string info_type : info_types){

                info_end = row.find(divider,info_start);

                //if not found 3 dividers Exit Failure
                if(info_end == std::string::npos){
                    std::cout << "Error: empty field" << std::endl;
                    return 1;
                }
                info = row.substr(info_start,info_end);
                bool contain_info = false;

                for(char c : info){
                   if(c != ' '){
                        contain_info = true;
                   }
                }
                if(not contain_info){
                    std::cout << "Error: empty field" << std::endl;
                    return 1;
                }
            }

            if(divider_amount != 3 ){
                std::cout << "Error: empty field" << std::endl;
                return 1;
            }
        }

        input_file.close();

        std::string command;
            //remember to close the file

    }}
