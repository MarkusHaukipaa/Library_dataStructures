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
    //add a new book with its title,reservation status,
    //to the authors collection

    Book book{author,title,reservations};
    addAuthor(author);
    collection_.at(author).push_back(book);
}

std::set<std::string> Library::getAuthorsBooks(std::string author){
    //gets authors books by its title
    std::set<std::string> authors_book_title = {};

    for(Book const book : collection_.at(author)){
        authors_book_title.insert(book.title);
    }

    return authors_book_title;
}

Collection Library::getCollection(){
    //get collection
    return collection_;
}

bool Library::authorExists(std::string authors_name){
    //checks author exists
    return (collection_.find(authors_name) != collection_.end());

}
int Library::getReservationStatus(std::string author, std::string &title){
    //returns the reservation status of a book
    for(Book const book : collection_.at(author)){
        if(book.title == title){
            return book.reservations;
        }
    }
    return 404; // just for causion.
}
