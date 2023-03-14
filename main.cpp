/* Library
 *
 * Description:
 *   The program makes a database of librarys out of input file given.
 *   The library is works similary to a real one. There is a map
 *   of libraries and library objects. Those objects contain
 *   information of the libraries books and its author,title and
 *   reservationstatus.
 *   File is read in lines that contain 4 lines of info seperated with ';'.
 *   File is read only once and thats how the library is made.
 *   There is a interface where you can choose what to do:
 *   -You can know what libraries are in the database.
 *   -What books are loanable straight away with their author.
 *   -What material a certain library holds. (authors,books)
 *   -What books are in a library from a certain author and their
 *   reservation status
 *   -a certain authors books reservation status
 *   -what books are reservable straightaway and where.
 *
 *  The program ends with the users end command quit.
 *
 * Programs writer
 * Name: Markus Haukipää
 * Student number: 150294591
 * Username: rkmaha
 * E-Mail: markus.haukipaa@tuni.fi
 *
 * Notes:
 * in lots of places more functions would be needed to make the code cleaner.
 * */
 *
*/
#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <vector>
#include <set>
#include "library.hh"
#include <algorithm>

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
bool validLine(std::vector<std::string> const &parts,
               unsigned long long  wanted_field_count){
    //checks that the line has 4 parts of informatio

    return parts.size() == wanted_field_count;
}

std::vector<std::string> split( std::string const &s, char delimiter){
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
void getMaterial(Database &db, std::string library_name){
    //prints librarys book collection and authors of the books
    //in alphabetical order

    std::string author = "";

    for(auto const pair : db.at(library_name).getCollection()){
        author = pair.first;
        std::set<std::string> book_titles
                = db.at(library_name).getAuthorsBooks(author);
        for(std::string title : book_titles)
            std::cout << author + ": " + title << std::endl;
    }
}

void printLoanableBooks(Database &db){
    //print all on the shelf loanable books (reservation=0)
    std::set<std::string> loanable_authors = {};
    std::map<std::string, std::string> loanable_books_authors = {};
    std::string author = "";
    std::set<std::string> book_titles = {};
    std::string library_name = "";
    int r = 0;

    for(auto pair : db){
        library_name = pair.first;

        for(auto author_book : pair.second.getCollection()){
            author = author_book.first;
            book_titles = db.at(library_name).getAuthorsBooks(author);
            for(std::string title : book_titles){
                r = db.at(library_name).getReservationStatus(author,title);
                if(r == 0){
                    loanable_authors.insert(author);
                    loanable_books_authors.insert({title,author});
                }
            }
        }
    }
    for(std::string author_name : loanable_authors){
        for(auto book_author : loanable_books_authors){
            if(book_author.second == author_name){
                std::cout << author_name << ": "
                          << book_author.first << std::endl;
            }
        }
    }
}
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
bool libraryExists(Database const &db, std::string &library_name){
    //checks that the library is a real one
    return db.find(library_name) != db.end();
}
void printAuthorsBooks(Database &db,
                       std::string author,
                       std::string library_name){
    //prints spesific authors books in alphabetical order
    //from a spesific library and its reservation status

    std::set<std::string> book_titles = db.at(library_name).getAuthorsBooks(author);

    for(std::string title : book_titles){
        int reservations = db.at(library_name).getReservationStatus(author,title);

        if(reservations == 0){
            std::cout << title << " --- on the shelf" << std::endl;
        }else{
            std::cout << title << " --- " << reservations << " reservations" << std::endl;
        }
    }

}

void reservableBooks(Database &db, std::string author,std::string title){
    //prints the reservable books and if prints if there are problems
    //with the info or reservation status

    int r = 0;
    std::map<std::string,int> librarys_reservations = {};
    std::vector<int> reservation_amounts = {};
    std::set<std::string> book_titles = {};
    std::vector<std::string>  libraries_with_libraries = {};

    for(auto pair : db){
        if(pair.second.authorExists(author)){
            libraries_with_libraries.push_back(pair.first);
        }
    }
    if(libraries_with_libraries.empty()){
        std::cout<< "Book is not a library book"
                 << std::endl;
    }else{
        for(std::string library_name : libraries_with_libraries){

            book_titles = db.at(library_name).getAuthorsBooks(author);

            for(std::string book_name : book_titles){
                if(title == book_name){
                    r = db.at(library_name).getReservationStatus(author,title);
                    librarys_reservations.insert({library_name,r});
                    reservation_amounts.push_back(r);
                }
            }
        }
        if(librarys_reservations.empty()){
            std::cout << "Book is not a library book" << std::endl;

        }else{
            int lowest_reservation_status
                    = *std::min_element(std::begin(reservation_amounts),
                                       std::end(reservation_amounts));

            if(lowest_reservation_status >= 100){
                //too many reservations
                std::cout << "Book is not reservable from any library"
                          << std::endl;
            }else{
                if (lowest_reservation_status == 0){
                    std::cout << "on the shelf" << std::endl;
                for(auto lr : librarys_reservations){
                    if(lr.second == lowest_reservation_status){
                        std::cout << "--- " << lr.first << std::endl;
                    }
                }}else{
                    std::cout << lowest_reservation_status << " reservations" << std::endl;

                    for(auto lr : librarys_reservations){
                        if(lr.second == lowest_reservation_status){
                            std::cout << "--- " << lr.first << std::endl;
                        }
                    }
                }}
        }
    }
}
int main(){
    Database database = {};
    std::string filename = "";
    std::cout << "Input file: ";
    std::getline(std::cin, filename);

    if(not succesfullyReadFile(filename, database)){
        return EXIT_FAILURE;
    }else{
        std::string command = "";
        std::vector<std::string> command_vector = {};
        while(true){
            std::cout << "lib> ";
            std::getline(std::cin, command);
            command_vector = split(command,' ');

            if(command == "quit"){break;}

            else if(command == "libraries"){
                printLibraries(database);
            }
            else if(command == "loanable"){
                printLoanableBooks(database);
            }

            else if(command_vector.empty()){
                std::cout<< "Error: wrong number of parameters"
                         << std::endl;
            }
            else if(command_vector.at(0) == "material"){
                if(not validLine(command_vector, 2)){
                    std::cout<< "Error: wrong number of parameters"
                             << std::endl;
                }else{
                    std::string library_name = command_vector.at(1);
                    if(libraryExists(database,library_name)){
                        getMaterial(database,library_name);
                    }else{
                        std::cout<< "Error: unknown library"
                                 << std::endl;
                    }
                }
            }

            else if(command_vector.at(0) == "books"){
                if(not validLine(command_vector,3)){
                    std::cout<< "Error: wrong number of parameters"
                             << std::endl;
                }else{
                    std::string library = command_vector.at(1);
                    std::string authors = command_vector.at(2);

                    if(not libraryExists(database,library)){
                        std::cout<< "Error: unknown library"
                                 << std::endl;
                    }
                    else if(not database.at(library).authorExists(authors)){
                        std::cout<< "Error: unknown author"
                                 << std::endl;
                    }
                    else{
                        printAuthorsBooks(database,authors, library);
                    }
                }
            }

            else if(command_vector.at(0) == "reservable"){
                if(command_vector.size() < 3){
                    std::cout<< "Error: wrong number of parameters"
                             << std::endl;
                }else{
                    std::string author = command_vector.at(1);
                    std::string book =  vectorsToString(command_vector);
                    reservableBooks(database, author, book);
                }
            }

            //go through without founding a corresponding command
            else{
                std::cout << "Error: unknown command" << std::endl;
            }
        }
    }
}
