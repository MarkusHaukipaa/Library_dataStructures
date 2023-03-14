#include "library.hh"

Library::Library(std::string const &name):
    name_(name),
    collection_({}){
}

void Library::addAuthor(const std::string &author){
    // Check if the writer exists already and add them if not
    if(collection_.find(author) == collection_.end()){
        collection_.insert({author,{}});
    }
}

void Library::addBook(std::string author, std::string title, int reservations){
//add a new book with its title,reservation status, to the authors collection
    Book book{author,title,reservations};
    addAuthor(author);
    collection_.at(author).push_back(book);
}

/*int Library::getReservationStatus(std::string author, std::string &title){
//returns the reservation status of a book
    for(Book book : collection_.at(author)){
        if(book.title == title){
            return
        }
    }
}*/
