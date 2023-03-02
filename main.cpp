#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <vector>
#include <set>

//author with books name and reservation status
using Author = std::map<std::string,int>;
using Library = std::set<Author>;

int main()
{
    std::string file_name = "";
    std::cout << "Input file: ";
    std::getline(std::cin, file_name);

    std::ifstream input_file("tst");

    if (not input_file){
        std::cout << "Error: input file cannot be opened" << std::endl;
        return 1;
    }else{

        std::string row ="" ;
        const char divider = ';';
        std::string::size_type info_start = 0;
        std::string::size_type info_end = 0;
        const std::vector<std::string> info_types = {"library","author",
                                                 "book"};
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

                info = row.substr(info_start,info_end-info_start);
                bool contain_info = false;

                for(char c : info){
                   if(c != ' '){
                        contain_info = true;
                   }
                }
                if(not contain_info || info.length() == 0){
                    std::cout << "Error: empty field" << std::endl;
                    return 1;
                }else{
                    info_start = info_end+1; //starts reading from the end of the next one
                }}

        }

        input_file.close();

        std::string command;
            //remember to close the file

    }}
