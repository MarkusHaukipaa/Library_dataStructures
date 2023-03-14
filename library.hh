#ifndef LIBRARY_HH
#define LIBRARY_HH

#include <string>
#include <map>
#include <vector>

struct Book
{
    std::string author = "";
    std::string title = "";
    int reservations = 0;
};

using Collection = std::map <std::string, std::vector<Book>>;

class Library
{
public:
    Library(std::string const &name);
    void addAuthor(std::string const & author);
    void addBook(std::string author, std::string title, int reservations);
    int getReservationStatus (std::string author, std::string &title);

private:
    std::string name_ = "";
    Collection collection_= {};
};

#endif // LIBRARY_HH
