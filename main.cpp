#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <vector>
#include <set>
#include "library.hh"

enum INFOTYPES {LIBRARY, AUTHOR, BOOK_TITLE, RESERVATION, NUMBER_OF_INFOTYPES};

using Database = std::map <std::string , Library>;

bool containsInfo(std::vector<std::string> &parts){
    //checks that any of the info parts isn't just full of spaces
    bool info_included = false;

    for(std::string part : parts ){
        info_included = false;
        for(char c : part){
            if(c != ' '){
                info_included = true;
                break;
            }
        }
        if(not info_included){
            return false;
        }
    }
    return true;
}
bool validLine(std::vector<std::string> &parts){
    //checks that the line has 4 parts of information

    return parts.size() == NUMBER_OF_INFOTYPES; //4
}

std::vector<std::string> split(const std::string& s){
    //splits the given file row to a vector

    char const delimiter = ';';
    std::vector<std::string> result = {};
    std::string tmp = s;

    while(tmp.find(delimiter) != std::string::npos)
    {
        std::string new_part = tmp.substr(0, tmp.find(delimiter));
        tmp = tmp.substr(tmp.find(delimiter)+1, tmp.size());
        if(not new_part.empty())
        {
            result.push_back(new_part);
        }
    }
    if(not tmp.empty())
    {
        result.push_back(tmp);
    }
    return result;
}

bool succesfullyReadFile(std::string const &filename, Database &db){
    //reads the file and puts the file info to the database
    //and returns bool value of the success

    std::ifstream input_file("tst");

    if (not input_file){
        std::cout << "Error: input file cannot be opened" << std::endl;
        return false;
    }else{
        std::string row ="" ;
        std::vector<std::string> line_parts = {};

        while(std::getline(input_file,row)){
            line_parts = split(row);

            if(validLine(line_parts) && containsInfo(line_parts)){
                //info to the variables
                std::string library_name = line_parts.at(LIBRARY);//0
                std::string author = line_parts.at(AUTHOR);//1
                std::string title = line_parts.at(BOOK_TITLE);//2
                std::string reservation = line_parts.at(RESERVATION);//3

                //add a library if it is not in database yet
                if(db.find(library_name) == db.end()){
                    db.insert({library_name,Library(library_name)});
                }
                int r = 0;
                if(reservation != "on-the-shelf"){
                    r = std::stoi(reservation);
                }
                db.at(library_name).addBook(author,title,r);
            }else{
                std::cout << "Error: empty field" << std::endl;
                return false;
            }
        }
    }
input_file.close();
return true;
}
void printLibraries(Database const &db){
    //prints the librarys in aplhabetical order
    for(Database::const_iterator iter = db.begin();
        iter != db.end();
        iter++){
        std::cout << iter->first <<std::endl;
    }
}
int main(){
    Database database = {};
    std::string filename = "";
    std::cout << "Input file: ";
    std::getline(std::cin, filename);
    if(not succesfullyReadFile("tst", database)){
        return EXIT_FAILURE;
    }else{
        std::string command = "";
        while(true){
            std::cout << "lib> ";
            std::getline(std::cin, command);

            if(command == "quit"){break;}

            if(command == "libraries"){
                printLibraries(database);
            }
        }
    }
}
