#include <iostream>
#include <vector>
#include <string>
using namespace std;

//////// BASE CLASS ////////
class LibraryResource
{
protected:
    int resourceID;
    string title;
    string author;
    bool isAvailable;
    string type;

public:
    LibraryResource(int r_id = 0, string t = "", string a = "", bool av = true, string ty = "")
    {
        resourceID = r_id;
        title = t;
        author = a;
        isAvailable = av;
        type = ty;
    }

    int getResourceID()
    {
        return resourceID;
    }

    string getTitle()
    {
        return title;
    }

    string getAuthor()
    {
        return author;
    }

    bool getAvailability()
    {
        return isAvailable;
    }

    void setAvailability(bool isAvailable)
    {
        this->isAvailable = isAvailable;   // this pointer
    }

    void displayDetails()
    {
        cout << "ID: " << resourceID
            << ", Title: " << title
            << ", Author: " << author
            << ", Type: " << type
            << ", Available: ";

        if (isAvailable)
            cout << "Yes";
        else
            cout << "No";

        cout << endl;
    }

    int calculateLateFee(int daysLate)
    {
        if (type == "Book")
            return daysLate * 5;
        else if (type == "Magazine")
            return daysLate * 3;
        else if (type == "DVD")
            return daysLate * 10;
        else
            return 0;
    }
};

//////// DERIVED CLASSES ////////

class Book : public LibraryResource
{
private:
    string ISBN;
    int pageCount;

public:
    Book(int id, string t, string a, string isbn, int pages)
        : LibraryResource(id, t, a, true, "Book")
    {
        ISBN = isbn;
        pageCount = pages;
    }
};

class Magazine : public LibraryResource
{
private:
    int issueNumber;

public:
    Magazine(int id, string t, string a, int issue)
        : LibraryResource(id, t, a, true, "Magazine")
    {
        issueNumber = issue;
    }
};

class DVD : public LibraryResource
{
private:
    int duration;

public:
    DVD(int id, string t, string a, int dur)
        : LibraryResource(id, t, a, true, "DVD")
    {
        duration = dur;
    }
};

//////// MEMBER CLASS ////////

class LibraryMember
{
private:
    int memberID;
    string name;
    vector<LibraryResource> borrowedItems;   // composition

public:
    LibraryMember(int id = 0, string n = "")
    {
        memberID = id;
        name = n;
    }

    int getMemberID()
    {
        return memberID;
    }

    string getName()
    {
        return name;
    }

    void borrowResource(LibraryResource res)
    {
        if (!res.getAvailability())
        {
            cout << "Resource already borrowed.\n";
            return;
        }

        res.setAvailability(false);
        borrowedItems.push_back(res);

        cout << "Resource borrowed successfully.\n";
    }

    void returnResource(int id)
    {
        for (int i = 0; i < borrowedItems.size(); i++)
        {
            if (borrowedItems[i].getResourceID() == id)
            {
                borrowedItems.erase(borrowedItems.begin() + i);
                cout << "Returned successfully.\n";
                return;
            }
        }

        cout << "Resource not found.\n";
    }

    void displayBorrowedItems()
    {
        if (borrowedItems.empty())
        {
            cout << "No borrowed items.\n";
            return;
        }

        for (int i = 0; i < borrowedItems.size(); i++)
        {
            borrowedItems[i].displayDetails();
        }
    }

    int calculateTotalLateFee(int daysLate)
    {
        int total = 0;

        for (int i = 0; i < borrowedItems.size(); i++)
        {
            total += borrowedItems[i].calculateLateFee(daysLate);
        }

        return total;
    }

    LibraryMember* setName(string name)
    {
        this->name = name;   // this pointer
        return this;
    }

    friend void adminView(vector<LibraryResource>&, vector<LibraryMember>&);
};

//////// FRIEND FUNCTION ////////

void adminView(vector<LibraryResource>& resources, vector<LibraryMember>& members)
{
    cout << "\n===== ADMIN VIEW =====\n";

    cout << "\nAll Resources:\n";
    for (int i = 0; i < resources.size(); i++)
    {
        resources[i].displayDetails();
    }

    cout << "\nAll Members:\n";
    for (int i = 0; i < members.size(); i++)
    {
        cout << "Member ID: " << members[i].memberID
            << ", Name: " << members[i].name << endl;

        members[i].displayBorrowedItems();
    }
}

//////// MAIN FUNCTION ////////

int main()
{
    vector<LibraryResource> resources;
    vector<LibraryMember> members;

    int choice;

    do
    {
        cout << "\n1.Add Resource\n2.Add Member\n3.Borrow\n4.Return\n5.Show Resources\n6.Show Member Items\n7.Late Fee\n8.Admin View\n9.Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int type, id;
            string title, author;

            cout << "1.Book 2.Magazine 3.DVD\n";
            cin >> type;
            cin.ignore();

            cout << "Enter Title: ";
            getline(cin, title);

            cout << "Enter Author: ";
            getline(cin, author);

            cout << "Enter ID: ";
            cin >> id;

            if (type == 1)
            {
                string isbn;
                int pages;

                cout << "Enter ISBN: ";
                cin >> isbn;

                cout << "Enter Pages: ";
                cin >> pages;

                Book b(id, title, author, isbn, pages);
                resources.push_back(b);
            }

            else if (type == 2)
            {
                int issue;

                cout << "Enter Issue Number: ";
                cin >> issue;

                Magazine m(id, title, author, issue);
                resources.push_back(m);
            }

            else if (type == 3)
            {
                int duration;

                cout << "Enter Duration: ";
                cin >> duration;

                DVD d(id, title, author, duration);
                resources.push_back(d);
            }
        }

        else if (choice == 2)
        {
            int id;
            string name;

            cout << "Enter Member ID: ";
            cin >> id;
            cin.ignore();

            cout << "Enter Name: ";
            getline(cin, name);

            LibraryMember m(id, name);
            members.push_back(m);
        }

        else if (choice == 3)
        {
            int mid, rid;

            cout << "Enter Member ID: ";
            cin >> mid;

            cout << "Enter Resource ID: ";
            cin >> rid;

            for (int i = 0; i < members.size(); i++)
            {
                if (members[i].getMemberID() == mid)
                {
                    for (int j = 0; j < resources.size(); j++)
                    {
                        if (resources[j].getResourceID() == rid)
                        {
                            members[i].borrowResource(resources[j]);
                            resources[j].setAvailability(false);
                        }
                    }
                }
            }
        }

        else if (choice == 4)
        {
            int mid, rid;

            cout << "Enter Member ID: ";
            cin >> mid;

            cout << "Enter Resource ID: ";
            cin >> rid;

            for (int i = 0; i < members.size(); i++)
            {
                if (members[i].getMemberID() == mid)
                {
                    members[i].returnResource(rid);

                    for (int j = 0; j < resources.size(); j++)
                    {
                        if (resources[j].getResourceID() == rid)
                        {
                            resources[j].setAvailability(true);
                        }
                    }
                }
            }
        }

        else if (choice == 5)
        {
            for (int i = 0; i < resources.size(); i++)
            {
                resources[i].displayDetails();
            }
        }

        else if (choice == 6)
        {
            int id;

            cout << "Enter Member ID: ";
            cin >> id;

            for (int i = 0; i < members.size(); i++)
            {
                if (members[i].getMemberID() == id)
                {
                    members[i].displayBorrowedItems();
                }
            }
        }

        else if (choice == 7)
        {
            int id, days;

            cout << "Enter Member ID: ";
            cin >> id;

            cout << "Enter Days Late: ";
            cin >> days;

            for (int i = 0; i < members.size(); i++)
            {
                if (members[i].getMemberID() == id)
                {
                    cout << "Total Late Fee: "
                        << members[i].calculateTotalLateFee(days)
                        << endl;
                }
            }
        }

        else if (choice == 8)
        {
            adminView(resources, members);
        }

    } while (choice != 9);

    return 0;
}