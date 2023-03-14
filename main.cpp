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
bool validLine(std::vector<std::string> &parts, int wanted_field_count){
    //checks that the line has 4 parts of information

    return parts.size() == wanted_field_count; //4
}

std::vector<std::string> split(const std::string &s, char delimiter){
    //splits the given file row to a vector and ignores empty fields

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

    std::ifstream input_file(filename);

    if (not input_file){
        std::cout << "Error: input file cannot be opened" << std::endl;
        return false;
    }else{
        std::string row ="" ;
        std::vector<std::string> line_parts = {};

        while(std::getline(input_file,row)){
            line_parts = split(row,';');

            if(validLine(line_parts, NUMBER_OF_INFOTYPES) && containsInfo(line_parts)){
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
void printAuthorsBooks(Database database,std::string author)
 /*                                   void printLoanableBooks(Database const &database){
                                        /*prints all books and their author that are on the self
                                        and loanable (reservation = 0)

                                        std::set<std::string> loanable_books = {};

                                        for(Database::const_iterator iter = db.begin();
                                            iter != db.end();
                                            iter++){
                                            for(std::string author = iter->second.collection_)
                                        }

                                    }*/
void removeQuates(std::string &text){
    //removes quates if there are any adn returns the un quotet book title
    if(text.at(0) == '"' && text.at(text.size()-1)== '"'){
        text = text.substr(1,text.size()-2);
    }
}
std::string vectorsToString(std::vector<std::string> string_vector){
    //makes the string out of vectors
    std::string s = string_vector.at(2);

    //if book has a longer name with spaces.
    if(string_vector.size() != 3){
        for(unsigned long long i = 3; i < string_vector.size();i++){
            s += " " + string_vector.at(i);
        }
    }
    removeQuates(s);
    return s;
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
        std::vector<std::string> command_vector = {};
        while(true){
            std::cout << "lib> ";
            std::getline(std::cin, command);
            if(command == "quit"){break;}

            if(command == "libraries"){
                printLibraries(database);
            }
            if(command == "loanable"){
                /printLoanableBooks(database)
            }

            command_vector = split(command,' ');

            if(command_vector.at(0) == "material"){
                if(not validLine(command_vector, 2)){
                    std::cout<< "Error: wrong number of parameters"
                             << std::endl;
                }else{
                    std::string library_name = command_vector.at(1);
                    //printLibrarysMaterial(database,library_name);
                }
            }

            //other commands need more information
            if(command_vector.size() < 3){
                std::cout<< "Error: wrong number of parameters"
                         << std::endl;
            }

            if(command_vector.at(0) == "books"){
                std::string library_name = command_vector.at(1);
                std::string authors_name = command_vector.at(2);
                //printBooks(library_name,authors_name, database);
            }
            if(command_vector.at(0) == "reservable"){
                std::string author_name = command_vector.at(1);
                std::string book_name =  vectorsToString(command_vector);
                std::cout << book_name;
            }

            std::cout << "Error: unknown command" << std::endl;

        }
     //go through without founding a corresponding command
    }
}
