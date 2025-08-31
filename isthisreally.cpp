#include <iostream>   // for input and output
#include <vector>     // for using dynamic arrays (vector of books/users)
#include <string>     // for using string type
#include <fstream>    // for file handling (saving and loading data)
#include <algorithm>  // for searching/removing elements from vectors
#include <cctype>      // for isdigit
using namespace std;

// ========================== CLASS: Book ==========================
// Represents a single book in the library.
class Book {
private:
    string title;       // Book's title 
    string author;      // Book's author 
    string isbn;        //  ISBN 
    bool available;     // Availability (kung borrowed or not)

public:
    // Constructor: initializes a book with details
    Book(string t, string a, string i, bool avail = true)
        : title(t), author(a), isbn(i), available(avail) {}

    // Getter methods (to read private data)
    string getTitle() const { return title; }         // returns book title
    string getAuthor() const { return author; }       // returns book author
    string getISBN() const { return isbn; }           // returns book ISBN
    bool isAvailable() const { return available; }    // returns availability

    // Setter methods (to update private data)
    void setTitle(string t) { title = t; }
    void setAuthor(string a) { author = a; }
    void setISBN(string i) { isbn = i; }

    // to update availability (borrowed or returned)
    void setAvailability(bool status) { available = status; }

    // Display book details
    void display() const {
        cout << "Title: " << title
             << " | Author: " << author
             << " | ISBN: " << isbn
             << " | Status: " << (available ? "Available" : "Borrowed") 
             << endl;
    }

    //  to save book details into a file
    string toFileString() const {
        return title + "|" + author + "|" + isbn + "|" + (available ? "1" : "0");
    }
};

bool isValidISBN(const string& isbn) {
    if (isbn.empty()) return false;

if (isbn.length() < 10 || isbn.length() > 13) {
        return false;
    }
    
    for (char ch : isbn) {
        if (!(isdigit(ch) || ch == '-')) {
            return false;
        }
    }
    
  
    return true;
}

 
// Represents a user of the library.
class LibraryUser {
private:
    string userID;                //  ID of the user
    string name;                  // User's name
    vector<string> borrowedBooks; // List of ISBNs of borrowed books

public:
    // Constructor: initializes a user
    LibraryUser(string id, string n) : userID(id), name(n) {}

    // Getter methods
    string getUserID() const { return userID; }
    string getName() const { return name; }
    vector<string> getBorrowedBooks() const { return borrowedBooks; }

    // Setter methods
    void setName(string n) { name = n; }

    // Borrow a book (adds ISBN to borrowed list)
    void borrowBook(string isbn) {
        borrowedBooks.push_back(isbn);
    }

    // Return a book (removes ISBN from borrowed list)
    void returnBook(string isbn) {
        borrowedBooks.erase(remove(borrowedBooks.begin(), borrowedBooks.end(), isbn), borrowedBooks.end());
    }

    // Display borrowed books for this user
    void displayBorrowedBooks() const {
        cout << "User " << name << " (ID: " << userID << ") borrowed: ";
        if (borrowedBooks.empty()) {
            cout << "No books borrowed." << endl;
        } else {
            for (auto &b : borrowedBooks) {
                cout << b << " ";
            }
            cout << endl;
        }
    }

    // Convert user info into file format
    string toFileString() const {
        string result = userID + "|" + name + "|";
        for (size_t i = 0; i < borrowedBooks.size(); i++) {
            result += borrowedBooks[i];
            if (i != borrowedBooks.size() - 1) result += ",";
        }
        return result;
    }
};

 
// Represents the whole library (collection of books and users).
class Library {
private:
    vector<Book> books;           // List ng books in the library
    vector<LibraryUser> users;    // List ng registered users

public:
    // Constructor: loads data from files
    Library() {
        loadBooks();
        loadUsers();
    }

     
    void saveBooks() {
        ofstream fout("books.txt");
        for (auto &book : books) {
            fout << book.toFileString() << endl;
        }
        fout.close();
    }

     
    void saveUsers() {
        ofstream fout("users.txt");
        for (auto &user : users) {
            fout << user.toFileString() << endl;
        }
        fout.close();
    }

     
    void loadBooks() {
        ifstream fin("books.txt");
        if (!fin) return; // skip if no file exist, oki?
        string line;
        while (getline(fin, line)) {
            size_t pos1 = line.find("|");
            size_t pos2 = line.find("|", pos1 + 1);
            size_t pos3 = line.find("|", pos2 + 1);
            string title = line.substr(0, pos1);
            string author = line.substr(pos1 + 1, pos2 - pos1 - 1);
            string isbn = line.substr(pos2 + 1, pos3 - pos2 - 1);
            bool available = (line.substr(pos3 + 1) == "1");
            books.push_back(Book(title, author, isbn, available));
        }
        fin.close();
    }

     
    void loadUsers() {
        ifstream fin("users.txt");
        if (!fin) return;
        string line;
        while (getline(fin, line)) {
            size_t pos1 = line.find("|");
            size_t pos2 = line.find("|", pos1 + 1);
            string id = line.substr(0, pos1);
            string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
            LibraryUser user(id, name);

            string borrowed = line.substr(pos2 + 1);
            if (!borrowed.empty()) {
                size_t start = 0, end;
                while ((end = borrowed.find(",", start)) != string::npos) {
                    user.borrowBook(borrowed.substr(start, end - start));
                    start = end + 1;
                }
                user.borrowBook(borrowed.substr(start));
            }
            users.push_back(user);
        }
        fin.close();
    }

    
    void addBook(string title, string author, string isbn) {
    	
    	 if (!isValidISBN(isbn)) {  
            cout << "***** Invalid ISBN! Please enter a valid ISBN. *****" << endl;
            return;
        }
    	
    	
    	for(auto &b : books){
    		if(b.getISBN()==isbn){
    			cout<<"******Book with this ISBN already exist!!!******  "<<endl;
    			return;
			}
		}
        books.push_back(Book(title, author, isbn));
        cout << "******Book added successfully!******" << endl;
    }

                    
    void removeBook(string isbn) {
        auto it = remove_if(books.begin(), books.end(), [&](Book &b) { return b.getISBN() == isbn; });
        if (it != books.end()) {
            books.erase(it, books.end());
            cout << "******Book removed successfully!******" << endl;
        } else {
            cout << "Book not found!" << endl;
        }
    }

     
    void displayAllBooks() {
    	cout << "                \n               * * * * * * * * * * * *               ";
        cout << "                \n               *    List of Books    *               ";
		cout << "                \n               * * * * * * * * * * * *               "<< endl;
		cout << "\n                         \n";
        for (auto &book : books) {
            book.display();
        }
        cout << "                 \n" << endl;
    }

     
    // Register new user
    void registerUser(string id, string name) {
    	
    	 for (auto &u : users) {
        if (u.getUserID() == id) {
            cout << "***** User ID already exists! *****\n";
            return;
        }
    }

    users.push_back(LibraryUser(id, name));
    cout << "User registered successfully!" << endl;
}
       

   
    void removeUser(string id) {
        auto it = remove_if(users.begin(), users.end(), [&](LibraryUser &u) { return u.getUserID() == id; });
        if (it != users.end()) {
            users.erase(it, users.end());
            cout << "User removed successfully!" << endl;
        } else {
            cout << "User not found!" << endl;
        }
    }

    
    void displayAllUsers() {
    	cout << "\n               * * * * * * * * *   ";
        cout << "\n               * List of Users *   "; 
        cout << "\n               * * * * * * * * *   " << endl;
        cout << "\n                         \n";
        for (auto &user : users) {
            cout << "User ID: " << user.getUserID()
                 << " | Name: " << user.getName() << endl;
            user.displayBorrowedBooks();
        }
        cout << "                \n" << endl;
    }

 
    // Borrow a book
    void borrowBook(string isbn, string userID) {
        for (auto &book : books) {
            if (book.getISBN() == isbn && book.isAvailable()) {
                for (auto &user : users) {
                    if (user.getUserID() == userID) {
                    	
                    	auto borrowed = user.getBorrowedBooks();
                    if (find(borrowed.begin(), borrowed.end(), isbn) != borrowed.end()) {
                        cout << "***** You have already borrowed this book! *****\n";
                        return;
                    }
                        book.setAvailability(false);
                        user.borrowBook(isbn);
                        cout << user.getName() << " borrowed " << book.getTitle() << endl;
                       
                        return;
                    }
                }
            }
        }
        cout << "*****Book not available or user not found!*****" << endl;
    }

    // Return a book
    void returnBook(string isbn, string userID) {
        for (auto &book : books) {
            if (book.getISBN() == isbn && !book.isAvailable()) {
                for (auto &user : users) {
                    if (user.getUserID() == userID) {
                    	
                    	 auto borrowedBooks = user.getBorrowedBooks();
                    if (find(borrowedBooks.begin(), borrowedBooks.end(), isbn) == borrowedBooks.end()) {
                        cout << "***** This user didn’t borrow this book! *****\n";
                        return;
                    }
                        book.setAvailability(true);
                        user.returnBook(isbn);
                        cout << user.getName() << " Returned " << book.getTitle() << endl;
                        return;
                    }
                }
            }
        }
        cout << "*****Book not found or not borrowed!*****" << endl;
    }
    bool userExist(const string & userID) const{
	 for (auto&u : users){
	 	if(u.getUserID()== userID)
	 	return true;
	 }
	 return false;
	}
};


 
int main() {
    Library library; // main library obj.
    bool borrowedThisSession = false; // check if any book was borrowed
    bool addedThisSession = false;    // to  check if any book was added
    int choice; // stores the user's menu choice

    do {
        
        cout << "\n              * * * * * * * * * * * * * * * * * * ";
        cout << "\n              *  LIBRARY MENU FOR GENERAL USERS *  ";
        cout << "\n              * * * * * * * * * * * * * * * * * * \n";
        cout << "\n1. Display All Books\n";
        cout << "2. Borrow Book\n";
		cout << "3. Return Book\n";
	    cout << "4. Library Management\n";
		cout << "5. Exit\n";
        cout << "Enter choice: ";
       
        
        while (!(cin>>choice)){
        	cin.clear(); 
        	cin.ignore(numeric_limits<streamsize>::max(), '\n');
        	cout<<"***** Invalid input! Enter a number! *****";
		}
        cin.ignore();

    
        string title, author, isbn, id, name;

        switch (choice) {
            case 1:{ 
            
               cout<<"Enter your user ID: ";
               getline(cin, id);
               
               //check if reg. user.
               if (!library.userExist(id))
			   {
               	cout<<"You are not registered user! Register first to view books.\n";
			   }
			   else
			   {
			   	library.displayAllBooks();
			   }
            
                break;
            }
			
            case 2: {
           
            
            //cin.ignore(numeric_limits<streamsize>::max(), '\n');
            
                cout << "Enter User ID: "; 
                
               
                getline(cin, id);
                
               
                //checking if reg. user
                 if (!library.userExist(id))
			   {
               	cout<<"You are not registered user! Register first to borrow books.\n";
			   }
			   else
			   {
			   
				cout << "Enter ISBN to borrow: ";
				getline(cin, isbn);
                library.borrowBook(isbn, id);
                borrowedThisSession = true;
            }
                break;
			
			}
  
            case 3: {
                 cout << "Enter User ID: ";
                 getline(cin, id);
                 
                 //check ulit
                  if (!library.userExist(id))
			   {
               	cout<<"You are not registered user! Register first to return books.\n";
			   }
            else
            {
            	cout << "Enter ISBN to return: ";
                getline(cin,isbn);
                library.returnBook(isbn, id);
			}
                
                break;
				
			}
 
            case 4:{
				
			int libChoice;
            
        do{
            	
            cout << "\n                * * * * * * * * * * * *  ";
            cout << "\n                *  LIBRARY MANAGEMENT *  ";
            cout << "\n                * * * * * * * * * * * *\n";
		    cout << "\n1. Add Book\n";
            cout << "2. Remove Book  \n";
            cout << "3. Register User\n";
            cout << "4. Remove User\n";
            cout << "5. Display All Users\n";
			cout << "6. Back to Library Menu General User\n";
			cout <<"Enter choice: ";
			
		while (!(cin>> libChoice)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout<<"Invalid input. Enter a number: ";
		}	
		
		cin.ignore();
		
		  switch (libChoice){
		  	
		  	case 1:  

                 cout << "Enter Title: ";
				  
				  getline(cin, title);
                 cout << "Enter Author: "; getline(cin, author);
                 cout << "Enter ISBN: "; getline(cin, isbn);
                 library.addBook(title, author, isbn);
                 addedThisSession = true;
                break;
                
            case 2: // Remove book
                 cout << "Enter ISBN to remove: "; cin >> isbn;
                 library.removeBook(isbn);
               break; 
               
            case 3: // Register user
                 cout << "Enter User ID: "; cin >> id;
                 cout << "Enter Name: "; cin.ignore(); getline(cin, name);
                 library.registerUser(id, name);
                break;
                
			case 4:	// Remove user
                 cout << "Enter User ID you want to remove: "; cin >> id;
                 library.removeUser(id);
                break;

            case 5: // Display all users
                 library.displayAllUsers();
                break;
		  	
		  	case 6: // return to G. Menu
		  	    cout<<"\n                                       \n    ";
                cout<<"....Returning to Library Menu for General User....";
                cout<<"\n                                       \n    ";
                
                break;
                
            default:
            	cout<<"invalid choice";
		  }	
		  
	}
	while (libChoice!=6);
	break;
}
			   
            case 5: { // Exit na tau 
                char confirm;
                if (borrowedThisSession) {
                    cout << " You borrowed books this session. Are you syure you want to exit? (y/n): ";
                    cin >> confirm;
                    if (confirm == 'n' || confirm == 'N') { choice = 0; break; }
                }
                if (addedThisSession) {
                    cout << " You added books this session. Are you sure you want to exit? (y/n): ";
                    cin >> confirm;
                    if (confirm == 'n' || confirm == 'N') { choice = 0; break; }
                }
                if (!borrowedThisSession && !addedThisSession) {
                    cout << "You did not borrow or add books. Are you sure you want to exit? (y/n): ";
                    cin >> confirm;
                    if (confirm == 'n' || confirm == 'N') { choice = 0; break; }
                }
               
                library.saveBooks();
                library.saveUsers();
                cout << "Goodbye! Thank you for Visiting!" << endl;
                break;
            }

            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 5);

    return 0;
}
