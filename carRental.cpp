#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <conio.h>
#include <iomanip>
using namespace std;
int main();

void my_strcpy(char *dest, const char *src) {
    while (*src) {
        
        *dest = *src;
        dest++;
        src++;
    }
    *dest = '\0';  
}

int my_strlen(const char *str) {
    int length = 0;
    while (*str != '\0') {
        length++;
        str++;
    }
    return length;
}
int my_strcmp(const char *str1, const char *str2) {
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return *(unsigned char *)str1 - *(unsigned char *)str2;
}


class carRent
{
private:
    int carId;
    char brand[30];
    char model[30];
    int carCount;
    int rate;
    static int nextBookingID;

public:
    void Menu();
    void add_car();
    void display_cars();
    void update_details();
    void delete_details();
    void summary();

void saveBookingID(int bookingID) {
    fstream file("bookingID.dat", ios::out | ios::binary);
    if (file.is_open()) {
        file.write(reinterpret_cast<const char*>(&bookingID), sizeof(bookingID));
        file.close();
    }
}
   int loadBookingID() {
    int bookingID = 0;
    fstream file("bookingID.dat", ios::in | ios::binary);
    if (file.is_open()) {
        file.read(reinterpret_cast<char*>(&bookingID), sizeof(bookingID));
        file.close();
    }
    return bookingID;
}

    

   void incrementBookingID() {
    int bookingID = loadBookingID();
    bookingID++;
    saveBookingID(bookingID);
}};

int carRent::nextBookingID = 1;

void carRent::Menu(){
while (true)
        {
            system("cls");
            int adminChoice;
            char again;
            cout << "\n\n\n\n\t\t\tCar Rental Service Admin Menu\n\n\n\n";
            cout << "1.Add New Car Details\n2.Show All Cars Details\n3.Update Existing Car Details\n4.Delete Car Details\n5.Summary\n6.Exit";
            cout << "\n\nEnter choice : ";
            cin >> adminChoice;
            switch (adminChoice)
            {
            case 1:
                do
                {
                    add_car();
                    cout << "\nDo you want to add another car details?? (Y/N) : ";
                    cin >> again;
                } while (again == 'y' || again == 'Y');
                system("cls");
                break;
            case 2:
                display_cars();
                break;
            case 3:
                update_details();
                break;
            case 4:
                delete_details();
                break;
            case 5:
                
                system("cls");
                summary();
                system("pause");
                system("cls");
                break;
            case 6:
                    main();
                break;
            }
        }
}

void carRent::add_car()
{
    system("CLS");
    fstream file;
    carRent obj;
    bool exist = false;
    cout << "-------------------------------" << endl;
    cout << "ADD CAR DETAILS" << endl;
    cout << "-------------------------------" << endl;
    char carIdStr[20];
    bool valid = false;

    while (!valid)
    {
        cout << "Enter Car ID: ";
        cin >> carIdStr;

        valid = true;
        for (int i = 0; carIdStr[i] != '\0'; ++i)
        {
            if (!isdigit(carIdStr[i]))
            {
                valid = false;
                cout << "Invalid input! Car ID must be an integer." << endl;
                break;
            }
        }
        if (valid)
        {
            carId = 0;
            for (int i = 0; carIdStr[i] != '\0'; ++i)
            {
                carId = carId * 10 + (carIdStr[i] - '0');
            }

            file.open("carDetails.dat", ios::in | ios::binary);
            if (file.is_open())
            {
                int temp_code;
                exist = false;
                while (file.read((char *)&temp_code, sizeof(temp_code)))
                {
                    file.seekg(sizeof(brand) + sizeof(model) + sizeof(carCount) + sizeof(rate), ios::cur);
                    if (temp_code == carId)
                    {
                        exist = true;
                        break;
                    }
                }
                file.close();
            }

            if (exist)
            {
                cout << "\t\t\tError: Item with ID " << carIdStr << " already exists." << endl;
                valid = false;
            }
        }
    }
    carId = 0;
    for (int i = 0; carIdStr[i] != '\0'; ++i)
    {
        carId = carId * 10 + (carIdStr[i] - '0');
    }

    cout << "Enter Car Brand: ";
    cin.getline(brand, 30);
    cin.getline(brand, 30);
    cout << "Enter Car Model: ";
    cin.getline(model, 30);

    char carCountStr[20];
    bool valid2 = false;

    while (!valid2)
    {
        cout << "Enter Number of Cars to Rent: ";
        cin >> carCountStr;

        valid2 = true;
        for (int i = 0; carCountStr[i] != '\0'; ++i)
        {
            if (!isdigit(carCountStr[i]))
            {
                valid2 = false;
                cout << "Invalid input! Car Count must be an integer." << endl;
                break;
            }
        }
    }
    carCount = 0;
    for (int i = 0; carCountStr[i] != '\0'; ++i)
    {
        carCount = carCount * 10 + (carCountStr[i] - '0');
    }

    cout << "Enter Car Rate(Per Day INR): ";
    cin >> rate;
    cout << "-------------------------------" << endl;
    file.open("carDetails.dat", ios::app | ios::binary);
    if (file.is_open())
    {
        file.write((char *)&carId, sizeof(carId));
        file.write((char *)&brand, sizeof(brand));
        file.write((char *)&model, sizeof(model));
        file.write((char *)&carCount, sizeof(carCount));
        file.write((char *)&rate, sizeof(rate));

        file.close();
    }
    else
    {
        cout << "Unable to open file." << endl;
    }
}

void carRent::display_cars()
{
    system("cls");
    fstream file("carDetails.dat", ios::in | ios::binary);
    if (file.is_open())
    {
        cout << "CAR DETAILS:" << endl;
        while (file.read((char *)&carId, sizeof(carId)))
        {
            file.read((char *)&brand, sizeof(brand));
            file.read((char *)&model, sizeof(model));
            file.read((char *)&carCount, sizeof(carCount));
            file.read((char *)&rate, sizeof(rate));

            cout << "Car ID: " << carId << endl;
            cout << "Brand: " << brand << endl;
            cout << "Model: " << model << endl;
            cout << "Car Count: " << carCount << endl;
            cout << "Rate(Per Day INR): " << rate << endl;
            cout << "--------------------------" << endl;
        }
        file.close();
        system("pause");
        system("cls");
    }
    else
    {
        cout << "Unable to open file." << endl;
    }
}

void carRent::update_details()
{
    system("cls");
    fstream f1, f2;
    f1.open("carDetails.dat", ios::in | ios::binary);
    f2.open("temp.dat", ios::out | ios::binary);
    int count = 0;
    int temp_carId;
    char temp_brand[30] = {0};
    char temp_model[30] = {0};
    int temp_carCount;
    int temp_rate;

    if (!f1)
    {
        cout << "Error while opening File!!";
        return;
    }

    cout << "--------------------------" << endl;
    cout << "Details Updation" << endl;
    cout << "--------------------------" << endl;

    cout << "\t\t---------------------------------------------------------------------------------" << endl;
    cout << "\t\t|  ID  |        BRAND       |        MODEL       |   RENT   |   CARS AVAILABLE  |" << endl;
    cout << "\t\t---------------------------------------------------------------------------------" << endl;

    int carId;
    char brand[30];
    char model[30];
    int carCount;
    int rate;

    while (f1.read((char *)&carId, sizeof(carId)))
    {
        f1.read((char *)brand, sizeof(brand));
        f1.read((char *)model, sizeof(model));
        f1.read((char *)&carCount, sizeof(carCount));
        f1.read((char *)&rate, sizeof(rate));

        cout << "\t\t| " << left << setw(4) << carId
             << " | " << left << setw(18) << brand
             << " | " << left << setw(18) << model
             << " | " << left << setw(8) << fixed << setprecision(2) << rate
             << " |         " << carCount << "         |" << endl;
    }

    cout << "\t\t---------------------------------------------------------------------------------" << endl;
    f1.clear();
    f1.seekg(0, ios::beg);
    cout << "Enter the Car ID you want to update details for" << endl;
    cout << "Enter ID : ";
    cin >> temp_carId;
    cin.ignore();

    while (f1.read((char *)&carId, sizeof(carId)))
    {
        f1.read((char *)brand, sizeof(brand));
        f1.read((char *)model, sizeof(model));
        f1.read((char *)&carCount, sizeof(carCount));
        f1.read((char *)&rate, sizeof(rate));

        if (temp_carId == carId)
        {
            int updateChoice;
            system("cls");

            cout << "---------------------------------" << endl;
            cout << "Updating Car Details for Car ID:\n"
                 << temp_carId << endl;
            cout << "---------------------------------" << endl;
            cout << "What do you want to update??\n"
                 << endl;
            cout << "1.Brand Name\n2.Model Name\n3.Car Count\n4.Rate\n5.Exit" << endl;
            cout << "---------------------------------" << endl;
            cout << "Enter Choice : ";
            cin >> updateChoice;
            cin.ignore();

            system("cls");

            switch (updateChoice)
            {
            case 1:
                cout << "\n\n\n\n\n-------------------------" << endl;
                cout << "Brand Name Updation" << endl;
                cout << "-------------------------" << endl;
                cout << "\n\n-------------------------" << endl;
                cout << "Current Brand Name : " << brand << endl;
                cout << "Update Brand Name : ";
                cin.getline(temp_brand, sizeof(temp_brand));

                my_strcpy(temp_model, model);
                temp_carCount = carCount;
                temp_rate = rate;
                break;

            case 2:
                cout << "\n\n-------------------------" << endl;
                cout << "Current Model Name : " << model << endl;
                cout << "Update Model Name : ";
                cin.getline(temp_model, sizeof(temp_model));

                my_strcpy(temp_brand, brand);
                temp_carCount = carCount;
                temp_rate = rate;
                break;

            case 3:
                cout << "\n\n-------------------------" << endl;
                cout << "Current Car Count : " << carCount << endl;
                cout << "Update Car Count : ";
                cin >> temp_carCount;
                cin.ignore();

                my_strcpy(temp_brand, brand);
                my_strcpy(temp_model, model);
                temp_rate = rate;
                break;

            case 4:
                cout << "\n\n-------------------------" << endl;
                cout << "Current Rent Rate : " << rate << endl;
                cout << "Update Rent Rate : ";
                cin >> temp_rate;
                cin.ignore();

                my_strcpy(temp_brand, brand);
                my_strcpy(temp_model, model);
                temp_carCount = carCount;
                break;

            case 5:
                break;

            default:
                cout << "Invalid choice." << endl;
                break;
            }

            f2.write((char *)&carId, sizeof(carId));
            f2.write(temp_brand, sizeof(temp_brand));
            f2.write(temp_model, sizeof(temp_model));
            f2.write((char *)&temp_carCount, sizeof(temp_carCount));
            f2.write((char *)&temp_rate, sizeof(temp_rate));
            count++;
        }
        else
        {
            f2.write((char *)&carId, sizeof(carId));
            f2.write(brand, sizeof(brand));
            f2.write(model, sizeof(model));
            f2.write((char *)&carCount, sizeof(carCount));
            f2.write((char *)&rate, sizeof(rate));
        }
    }
    f1.close();
    f2.close();
    if (count == 0)
    {
        cout << "Car Id Doesn't Exist!";
        update_details();
    }
    else
    {
        system("cls");
        cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\tDetails for Car Id " << temp_carId << " is updated successfully!!\n\n\n\n\n\n\n\n"
             << endl;
        system("pause");
        system("cls");
    }

    remove("carDetails.dat");
    rename("temp.dat", "carDetails.dat");
}

void carRent::delete_details()
{
    system("cls");
    int deleteChoice;
    fstream f1, f2;
    f1.open("carDetails.dat", ios::in | ios::binary);
    f2.open("temp.dat", ios::out | ios::binary);
    if (!f1)
    {
        cout << "Error opening file....";
    }
    else
    {
        int count = 0;

        cout << "--------------------------" << endl;
        cout << "Details Deletion" << endl;
        cout << "--------------------------" << endl;

        cout << "\t\t---------------------------------------------------------------------------------" << endl;
        cout << "\t\t|  ID  |        BRAND       |        MODEL       |   RENT   |   CARS AVAILABLE  |" << endl;
        cout << "\t\t---------------------------------------------------------------------------------" << endl;

        int carId;
        char brand[30];
        char model[30];


        int carCount;
        int rate;
        fstream file2;
        file2.open("carDetails.dat", ios::in | ios::binary);
        if (file2.is_open())
        {
            while (file2.read((char *)&carId, sizeof(carId)))
            {
                file2.read((char *)&brand, sizeof(brand));
                file2.read((char *)&model, sizeof(model));
                file2.read((char *)&carCount, sizeof(carCount));
                file2.read((char *)&rate, sizeof(rate));

                cout << "\t\t| " << left << setw(4) << carId
                     << " | " << left << setw(18) << brand
                     << " | " << left << setw(18) << model
                     << " | " << left << setw(8) << fixed << setprecision(2) << rate
                     << " |         " << carCount << "         |" << endl;
            }
            cout << "\t\t---------------------------------------------------------------------------------" << endl;
            file2.close();
        }
        else
        {
            cout << "Unable to open file." << endl;
        }

        cout << "Enter ID of Car you want to delete " << endl;
        cout << "Enter Car ID : ";
        cin >> deleteChoice;

        while (f1.read((char *)&carId, sizeof(carId)))
        {
            f1.read((char *)&brand, sizeof(brand));
            f1.read((char *)&model, sizeof(model));
            f1.read((char *)&carCount, sizeof(carCount));
            f1.read((char *)&rate, sizeof(rate));

            if (deleteChoice != carId)
            {
                f2.write((char *)&carId, sizeof(carId));
                f2.write((char *)&brand, sizeof(brand));
                f2.write((char *)&model, sizeof(model));
                f2.write((char *)&carCount, sizeof(carCount));
                f2.write((char *)&rate, sizeof(rate));
            }
            else
            {
                count++;
            }
        }
        f1.close();
        f2.close();

        if (count == 0)
        {
            cout << "Car ID do not exist....";
            system("pause");
        }
        else
        {
            system("cls");
            cout << "Car Detail for ID : " << deleteChoice << " is deleted successfully....\n\n\n\n"
                 << endl;
            system("pause");
            system("cls");
        }
        remove("carDetails.dat");
        rename("temp.dat", "carDetails.dat");
    }
}


void carRent::summary() {

    fstream filetemp;
    filetemp.open("rentalDetails.dat", ios::in | ios::binary);

    if (filetemp.is_open()) {
        int bookingId;
        char name[25];
        char brandtemp[30];  
        char modeltemp[30];  
        int no_ofcar_rent;
        int ratetemp;
        int totalrent;
        int duration;
        char date[15];
        char returndate[15];
        int totalEarnings = 0;

        cout << "\n\n\n\t\t\t\tRental Summary" << endl;
        cout << "--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
        cout << left << setw(12) << "Booking ID"
             << setw(20) << "User Name" 
             << setw(25) << "Car Brand" 
             << setw(25) << "Car Model" 
             << setw(15) << "Rent"
             << setw(15) << "Cars Rented" 
             << setw(15) << "No. of Days" 
             << setw(20) << "Total Rent" 
             << setw(15) << "Date" 
             << setw(10) << "Return Date"
             << endl;
        cout << "--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;

        
        while (filetemp.read((char *)&bookingId, sizeof(bookingId))) {
            filetemp.read((char *)&name, sizeof(name)); 
            filetemp.read((char *)&brandtemp, sizeof(brandtemp)); 
            filetemp.read((char *)&modeltemp, sizeof(modeltemp));  
            filetemp.read((char *)&ratetemp, sizeof(ratetemp));  
            filetemp.read((char *)&no_ofcar_rent, sizeof(no_ofcar_rent));
            filetemp.read((char *)&duration, sizeof(duration));
            filetemp.read((char *)&totalrent, sizeof(totalrent));
            filetemp.read((char *)&date, sizeof(date));
            filetemp.read((char *)&returndate, sizeof(returndate));

            cout << left << setw(10) << bookingId
                 << setw(25) << name 
                 << setw(25) << brandtemp   
                 << setw(25) << modeltemp  
                 << setw(15) << ratetemp
                 << setw(15) << no_ofcar_rent 
                 << setw(15) << duration
                 << setw(20) << totalrent 
                 << setw(15) << date 
                 << setw(15) << returndate
                 << endl;

            totalEarnings += totalrent;
        }

        cout << "--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
        cout << "Total Earnings: " << totalEarnings << endl;

        filetemp.close();
    } else {
        cout << "Unable to open rental details file for reading." << endl;
    }

    char userChoice;
    cout << "\nDo you want to delete some details? (Y/N): ";
    cin >> userChoice;

    if (userChoice == 'Y' || userChoice == 'y') {
        int deleteID;
        cout << "\nEnter the Booking ID of the rental detail to delete: ";
        cin >> deleteID;

        fstream fileRead("rentalDetails.dat", ios::in | ios::binary);
        fstream fileWrite("tempDetails.dat", ios::out | ios::binary);

        if (fileRead.is_open() && fileWrite.is_open()) {
            int bookingId;
            char name[25];
            char brandtemp[30];  
            char modeltemp[30];  
            int no_ofcar_rent;
            int ratetemp;
            int totalrent;
            int duration;
            char date[15];
            char returndate[15];
            bool deleted = false;

            while (fileRead.read((char *)&bookingId, sizeof(bookingId))) {
                fileRead.read((char *)&name, sizeof(name)); 
                fileRead.read((char *)&brandtemp, sizeof(brandtemp)); 
                fileRead.read((char *)&modeltemp, sizeof(modeltemp));  
                fileRead.read((char *)&ratetemp, sizeof(ratetemp));  
                fileRead.read((char *)&no_ofcar_rent, sizeof(no_ofcar_rent));
                fileRead.read((char *)&duration, sizeof(duration));
                fileRead.read((char *)&totalrent, sizeof(totalrent));
                fileRead.read((char *)&date, sizeof(date));
                fileRead.read((char *)&returndate, sizeof(returndate));

                if (bookingId != deleteID) {
                    fileWrite.write((char *)&bookingId, sizeof(bookingId));
                    fileWrite.write((char *)&name, sizeof(name));
                    fileWrite.write((char *)&brandtemp, sizeof(brandtemp));
                    fileWrite.write((char *)&modeltemp, sizeof(modeltemp));
                    fileWrite.write((char *)&ratetemp, sizeof(ratetemp)); 
                    fileWrite.write((char *)&no_ofcar_rent, sizeof(no_ofcar_rent));
                    fileWrite.write((char *)&duration, sizeof(duration));
                    fileWrite.write((char *)&totalrent, sizeof(totalrent));
                    fileWrite.write((char *)&date, sizeof(date));
                    fileWrite.write((char *)&returndate, sizeof(returndate));
                } else {
                    deleted = true;
                }
            }

            fileRead.close();
            fileWrite.close();

            remove("rentalDetails.dat");
            rename("tempDetails.dat", "rentalDetails.dat");

            if (deleted) {
                cout <<"Booking ID "<<deleteID<<" has been deleted successfully." <<endl;
            } else {
                cout <<"Booking ID "<<deleteID<< " not found."<<endl;
            }
        } else {
            cout << "Unable to open files for reading/writing." << endl;
        }
    } else {
        Menu();
    }
}

class user_menu : public carRent
{

    int carId;
    char brand[30];
    char model[30];
    int carCount;
    int rate;
    char brandtemp[30];
    char modeltemp[30];
    int carCounttemp;
    int ratetemp;

    
    int rent_choice;
    int no_ofcar_rent;
    int duration;
    int booking_rent;
    int finalrent;
    int totalrent;
    char name[25];
    char address[50];
    char phnumber[11];
    int day;
    int month;
    int year;
    char date[15];
    char returndate[15];
    bool carBooked; 
    

public:
    user_menu() : carBooked(false) {}
    void registerUser()
    {
        char userID[30], password[15];
        bool isValidPassword = false;
        bool isUniqueUsername = false;

        fstream file;

        system("cls");

        while (!isUniqueUsername)
        {
            cout << "\t\t\tEnter username : ";
            cin >> userID;

            file.open("login.dat", ios::in | ios::binary);
            if (!file)
            {
                cout << "error opening file...!";
                return;
            }

            char existingUserID[30];
            bool usernameExists = false;

            while (file.read((char *)&existingUserID, sizeof(existingUserID)))
            {

                if (my_strcmp(userID, existingUserID) == 0)
                {
                    usernameExists = true;
                    break;
                }

                file.seekg(sizeof(char[15]), ios::cur);
            }

            file.close();

            if (usernameExists)
            {
                cout << "\t\t\tUsername already exists!!! Please try again.\n";
            }
            else
            {
                isUniqueUsername = true;
            }
        }

        while (!isValidPassword)
        {
            cout << "\t\t\tEnter password : ";
            cin >> password;

            bool hasLetter = false, hasDigit = false, hasSpecial = false;

            for (int i = 0; i < my_strlen(password); ++i)
            {
                if (isalpha(password[i]))
                    hasLetter = true;
                else if (isdigit(password[i]))
                    hasDigit = true;
                else if (ispunct(password[i]))
                    hasSpecial = true;
            }

            if (hasLetter && hasDigit && hasSpecial && my_strlen(password) >= 8)
            {
                isValidPassword = true;
            }
            else
            {
                cout << "\t\t\tPassword must contain at least one letter, one number, one special character, and be at least 8 characters long.\n";
            }
        }

        file.open("login.dat", ios::app | ios::binary);
        if (!file)
        {
            cout << "error opening file...!";
        }
        else
        {
            file.write((char *)&userID, sizeof(userID));
            file.write((char *)&password, sizeof(password));
        }
        file.close();

        system("cls");
        cout << "\t\t\tRegistration successful...!";
    }

    bool login_User()
    {
        int count = 0;
        char userID[30], password[15], id[30], pass[15];
        int index = 0;

        cout << "\t\t\tEnter user ID and Password.\n";
        cout << "\t\t\tUser ID : ";
        cin >> userID;

        cout << "\t\t\tPassword : ";

        char ch;
        while (true)
        {
            ch = getch();
            if (ch == 13)
            {
                password[index] = '\0';
                break;
            }
            else if (ch == 8)
            {
                if (index > 0)
                {
                    cout << "\b \b";
                    index--;
                }
            }
            else if (index < 14)
            {
                password[index] = ch;
                cout << '*';
                index++;
            }
        }

        fstream file;
        file.open("login.dat", ios::in | ios::binary);
        while (file.read((char *)&id, sizeof(id)) && file.read((char *)&pass, sizeof(pass)))
        {
            if (my_strcmp(id, userID) == 0)
            {
                if (my_strcmp(pass, password) == 0)
                {
                    count++;
                    break;
                }
            }
        }

        if (count == 1)
        {
            cout << "\n\t\t\tLogin Successful...";
            system("pause");
            return true;
        }
        else
        {
            cout << "\n LOGIN ERROR \n Please check your username and password";
            system("pause");
            system("cls");
            return false;
        }

        file.close();
    }

    bool isValidPhoneNumber(const char *phnumber)
    {
        int length = my_strlen(phnumber);

        if (length != 10)
        {
            return false;
        }

        if (phnumber[0] !='9' && phnumber[0] !='8' && phnumber[0] !='7' && phnumber[0] !='6')
        {
        return false;
        }

        for (int i = 0; i < length; ++i)
        {
            if (phnumber[i] < '0' || phnumber[i] > '9')
            {
                return false;
            }
        }

        return true;
    }

    bool ValidDate(int day, int month, int year) {
                if (year < 2024){
                return false;}

                if (month < 1 || month > 12){
                     return false;}

                int monthdays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

                if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
                    monthdays[1] = 29;
                }

                if (day < 1 || day > monthdays[month - 1]){
                     return false;}

                return true;
            }

            void formatDate(int day, int month, int year, char *date) {
            sprintf(date, "%02d-%02d-%04d", day, month, year);
        }


  void bookbillexit()
    {
        int user_choice;
        bool valid_choice=false;
        while (!valid_choice) {
        system("cls");
        cout << "\t\t\t\t---------------------------------------" << endl;
        cout << "\t\t\t\t   Welcome to Car Rental Service !!!" << endl;
        cout << "\t\t\t\t---------------------------------------" << endl;
        cout << "\n\tChoose from the options below:\n" << endl;
        cout << "\n\t1.Book Car Now!\n\t2.Generate Report\n\t3.Exit\n" << endl;
        cout << "\tEnter Choice : ";
        cin >> user_choice;

    
        if (cin.fail()) {
            cin.clear(); 
            cin.ignore(1000, '\n');
            
        } else {
            
            if (user_choice == 1 || user_choice == 2 || user_choice == 3) {
                valid_choice = true;
            } else {
                cout << "Invalid choice. Please enter 1, 2, or 3." << endl;
            }
        }
    }
        
        fstream filetemp;
        system("cls");
        fstream file2;

        
        
        switch (user_choice)
        {

        case 1:
            cout << "\n\n\n\t\t\t\t\t\t\tCAR MENU" << endl;
            cout << "\t\t---------------------------------------------------------------------------------" << endl;
            cout << "\t\t|  ID  |        BRAND       |        MODEL       |   RENT   |   CARS AVAILABLE  |" << endl;
            cout << "\t\t---------------------------------------------------------------------------------" << endl;

            int carId;
            char brand[30];
            char model[30];
            int carCount;
            int rate;

            file2.open("carDetails.dat", ios::in | ios::binary);
            if (file2.is_open())
            {
                while (file2.read((char *)&carId, sizeof(carId)))
                {
                    file2.read((char *)&brand, sizeof(brand));
                    file2.read((char *)&model, sizeof(model));
                    file2.read((char *)&carCount, sizeof(carCount));
                    file2.read((char *)&rate, sizeof(rate));

                    cout << "\t\t| " << left << setw(4) << carId
                         << " | " << left << setw(18) << brand
                         << " | " << left << setw(18) << model
                         << " | " << left << setw(8) << fixed << setprecision(2) << rate
                         << " |         " << carCount << "         |" << endl;
                }
                cout << "\t\t---------------------------------------------------------------------------------" << endl;
                file2.close();
            }
            else
            {
                cout << "Unable to open file." << endl;
            }
            
            car_booking();
            
            
            break;

        case 2:
            if (!carBooked) {
                cout << "You must book a car before generating a bill." << endl;
                system("pause");
                system("cls");
                bookbillexit();
                break;
            }

             
            filetemp.open("rentalDetails.dat", ios::in | ios::binary);

            if (filetemp.is_open()) {
                int bookingId;
                char name[25];
                char brandtemp[30];  
                char modeltemp[30];  
                int no_ofcar_rent;
                int ratetemp;
                int totalrent;
                int duration;
                char date[15];
                char returndate[15];
    

                cout << "\n\n--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
                cout << "\t\t\t\tBilling Report" << endl;
                cout << "--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
                cout << left << setw(12) << "Booking ID"
                    << setw(20) << "User Name" 
                    << setw(25) << "Car Brand" 
                    << setw(25) << "Car Model" 
                    << setw(15) << "Rent"
                    << setw(15) << "Cars Rented" 
                    << setw(15) << "No. of Days" 
                    << setw(20) << "Total Rent" 
                    << setw(15) << "Date" 
                    << setw(10) << "Return Date"
                    << endl;
        cout << "--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;

                while (filetemp.read((char *)&bookingId, sizeof(bookingId))) {
                    filetemp.read((char *)&name, sizeof(name)); 
                    filetemp.read((char *)&brandtemp, sizeof(brandtemp)); 
                    filetemp.read((char *)&modeltemp, sizeof(modeltemp));  
                    filetemp.read((char *)&ratetemp, sizeof(ratetemp));  
                    filetemp.read((char *)&no_ofcar_rent, sizeof(no_ofcar_rent));
                    filetemp.read((char *)&duration, sizeof(duration));
                    filetemp.read((char *)&totalrent, sizeof(totalrent));
                    filetemp.read((char *)&date, sizeof(date));
                    filetemp.read((char *)&returndate, sizeof(returndate));

                     cout << left << setw(10) << bookingId
                          << setw(25) << name 
                          << setw(25) << brandtemp   
                          << setw(25) << modeltemp  
                          << setw(15) << ratetemp
                          << setw(15) << no_ofcar_rent 
                          << setw(15) << duration
                          << setw(20) << totalrent 
                          << setw(15) << date 
                          << setw(15) << returndate
                          << endl;
                    cout << "--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;
                }

                filetemp.close();
                } else {
                cout << "Unable to open rental details file for reading." << endl;
            }

                    system("pause");
                    system("cls");
                    bookbillexit();
                    break;

        case 3:
                main();

        default:
            bookbillexit();
        };
    }

    bool isInteger(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9') {
            return false;
        }
    }
    return true;
}

void getIntegerInput(int &input) {
    bool valid_input = false;
    while (!valid_input) {
        cin >> input;
        if (cin.fail()) {
            cin.clear(); 
            cin.ignore(10000, '\n');
            cout<<"Invalid input. Please enter an Integer."<<endl; 
        } else {
            valid_input = true;
        }
    }
}

  void car_booking() {
    while (true) { 
        cout << "\n\nEnter the CarID of the car you want to rent : " << endl;
        getIntegerInput(rent_choice);
        
        cout << "\nHow many of these cars do you want to rent ?" << endl;
        cout << "Enter : ";
        getIntegerInput(no_ofcar_rent);
        
        cout << "\nFor how many days do you want to rent ? " << endl;
        cout << "Time Duration : ";
        getIntegerInput(duration);
        
        fstream file("carDetails.dat", ios::in | ios::binary);
        if (file.is_open()) {
            bool carFound = false;
            bool validRequest = false; 

            while (file.read((char *)&carId, sizeof(carId))) {
                file.read((char *)&brand, sizeof(brand));
                file.read((char *)&model, sizeof(model));
                file.read((char *)&carCount, sizeof(carCount));
                file.read((char *)&rate, sizeof(rate));

                if (carId == rent_choice) {
                    carFound = true;

                    if (no_ofcar_rent > carCount) {
                        cout << "Cannot rent more cars than available. Only " << carCount << " cars are available." << endl;
                        file.close();
                        validRequest = false; 
                        break; 
                    }

                    booking_rent = rate;
                    validRequest = true; 
                    break;
                }
            }

            if (!carFound) {
                cout << "Car ID not found." << endl;
                file.close();
                system("cls"); 
                continue; 
            }

            if (!validRequest) {
                continue; 
            }

            file.close();

            int currentBookingID = loadBookingID();
            incrementBookingID();
            fstream tempFile("tempDetails.dat", ios::out | ios::binary);
            file.open("carDetails.dat", ios::in | ios::binary);
            if (file.is_open() && tempFile.is_open()) {
                while (file.read((char *)&carId, sizeof(carId))) {
                    file.read((char *)&brand, sizeof(brand));
                    file.read((char *)&model, sizeof(model));
                    file.read((char *)&carCount, sizeof(carCount));
                    file.read((char *)&rate, sizeof(rate));

                    if (carId == rent_choice) {
                        carCount -= no_ofcar_rent; 
                        if (carCount <= 0) {
                            continue;
                        }
                    }

                    tempFile.write((char *)&carId, sizeof(carId));
                    tempFile.write((char *)&brand, sizeof(brand));
                    tempFile.write((char *)&model, sizeof(model));
                    tempFile.write((char *)&carCount, sizeof(carCount));
                    tempFile.write((char *)&rate, sizeof(rate));
                }
                file.close();
                tempFile.close();

                remove("carDetails.dat");
                rename("tempDetails.dat", "carDetails.dat");
            } else {
                cout << "Unable to open file." << endl;
                system("pause");
                system("cls");
                break; 
            }

            system("cls");
            cout << "\n\n\n\n\n\n\n\n\n------------------------------------------------------" << endl;
            cout << "   You are renting " << no_ofcar_rent << " cars of CarID : " << rent_choice << " for " << duration << " days" << endl;
            cout << "------------------------------------------------------" << endl;
            cout << "\n\nYour rent per day for " << no_ofcar_rent << " cars will be : ";
            finalrent = booking_rent * no_ofcar_rent;
            cout << finalrent << endl;
            cout << "\nTotal Rent for " << duration << " days will be : ";
            totalrent = finalrent * duration;
            cout << totalrent << endl;
            cout << "\n------------------------------------------------------" << endl;
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n\n\n"
                 << endl;
            system("pause");
            system("cls");

            int amount;
            cout << "\n\n\n\n----------------" << endl;
            cout << "\n   User Details\n"
                 << endl;
            cout << "------------------" << endl;

            cout << "Enter Your Name : \n";
            cin.ignore();  
            cin.getline(name, 25);

            cout << "Enter Address : \n";
            cin.getline(address, 50);

            bool valid = false;
            while (!valid) {
                cout << "Enter Phone Number (10 digits Starting from 9,8,7,6): \n";
                cin >> phnumber;
                if (isValidPhoneNumber(phnumber)) {
                    valid = true;
                } else {
                    cout << "Invalid phone number. Please enter valid number of exactly 10 digits.\n";
                }
            }

            while (true) {
                char input[50];
                cout << "Enter Amount (" << totalrent << ") :\n";
                cin >> input;

                if (isInteger(input)) {
                    amount = 0;
                    for (int i = 0; input[i] != '\0'; i++) {
                        amount = amount * 10 + (input[i] - '0');
                    }

                    if (amount == totalrent) {
                        break;
                    } else {
                        cout << "Please enter the exact amount of your rent (" << totalrent << ")!!" << endl;
                    }
                } else {
                    cout << "Invalid input. Please enter an integer only." << endl;
                }
            }

            do {
                cout << "\nEnter date : "<<endl;
                cout<<"Day (dd): ";
                cin>>day;
                cout<<"Month (mm) : ";
                cin>>month;
                cout<<"Year (yyyy) : ";
                cin>>year;

                if(!ValidDate(day,month,year)){
                    cout<<"Please enter valid date."<<endl;
                }
            } while (!ValidDate(day, month, year));

            formatDate(day, month, year, date);
            my_strcpy(returndate,calculateReturnDate(day,month,year,duration));

            fstream file2;
            file2.open("carDetails.dat", ios::in | ios::binary);
            if (file2.is_open())
            {

                while (file2.read((char *)&carId, sizeof(carId)))
                {
                    file2.read((char *)&brand, sizeof(brand));
                    file2.read((char *)&model, sizeof(model));
                    file2.read((char *)&carCount, sizeof(carCount));
                    file2.read((char *)&rate, sizeof(rate));

                    if (carId == rent_choice)
                    {
                        my_strcpy(brandtemp , brand);
                        my_strcpy(modeltemp , model);
                        carCounttemp = carCount;
                        ratetemp = rate;
                        break;
                    }
                }
                file2.close();
            }
            else
            {
                cout << "Unable to open file." << endl;
            }





            fstream filetemp;
            filetemp.open("rentalDetails.dat", ios::out | ios::app | ios::binary);

            if (filetemp.is_open()) {
                
                filetemp.write((char *)&currentBookingID, sizeof(currentBookingID));
                filetemp.write((char *)&name, sizeof(name));
                filetemp.write((char *)&brandtemp, sizeof(brand));   
                filetemp.write((char *)&modeltemp, sizeof(model));   
                filetemp.write((char *)&ratetemp, sizeof(ratetemp));   
                filetemp.write((char *)&no_ofcar_rent, sizeof(no_ofcar_rent));
                filetemp.write((char *)&duration, sizeof(duration));
                filetemp.write((char *)&totalrent, sizeof(totalrent));
                filetemp.write((char *)&date, sizeof(date));
                filetemp.write((char *)&returndate, sizeof(returndate));
                filetemp.close();

                
            } else {
                cout << "Unable to open rental details file for writing." << endl;
            }

            cout << "\n\n\n\n\n\n\n\n";
            system("pause");
            system("cls");
            cout << "\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t\t\t\tOrder placed successfully!!!!\n\t\t\t\t\t\t\t\t\tThank you!!!\n\n\n\n\n\n\n\n";
            system("pause");
            system("cls");
            carBooked = true;
            bookbillexit();
            break; 
        } else {
            cout << "Unable to open file." << endl;
            system("pause");
            system("cls");
            break; 
        }
    }

}
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
int daysInMonth(int month, int year) {
    switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return isLeapYear(year) ? 29 : 28;
        default:
            return 0;
    }
}
char* calculateReturnDate(int day, int month, int year, int duration) {
    static char returndate[15];
    day += duration;

    while (day > daysInMonth(month, year)) {
        day -= daysInMonth(month, year);
        month++;

        if (month > 12) {
            month = 1;
            year++;
        }
    }

    
    formatDate(day, month, year, returndate);

    return returndate;  
}

void user()
    {
        int choice;
        bool flag = true;
        do
        {
            cout << "\n\n\n\n\t\t\t\t\t-----------------------------------------------------" << endl;
            cout << "\t\t\t\t\t|\t\t  CAR RENTAL SERVICE\t\t    |" << endl;
            cout << "\t\t\t\t\t-----------------------------------------------------" << endl;
            cout << "\t\t\t\t\t|\t\t\t\t\t\t    |";
            cout << "\n\t\t\t\t\t|\t\t1. Register\t\t\t    |\n\t\t\t\t\t|\t\t2. Login\t\t\t    |\n\t\t\t\t\t|\t\t3. Exit\t\t\t\t    |" << endl;
            cout << "\t\t\t\t\t|\t\t\t\t\t\t    |" << endl;
            cout << "\t\t\t\t\t-----------------------------------------------------" << endl;

            cout << "\t\t\t\t\t\t\tEnter choice: ";
            cin >> choice;
            if (choice != 1 && choice != 2 && choice != 3) {
            cin.clear(); 
            cin.ignore(1000, '\n');
            system("cls");  
            }
            else {
            
            system("CLS");

            switch (choice)
            {
            case 1:
                registerUser();
                break;
            case 2:

                if (login_User())
                {
                    bookbillexit();
                    flag = false;
                }
                else
                {
                    login_User();
                    system("pause");
                    system("CLS");
                }
                break;

            case 3:
                main();
                break;
            }}

            } while (flag);
        }
};

class adminCheck : public carRent
{
private:
    char adminPass[20] = "admin@123";
    char typedPass[20];
    int index = 0;

public:
    int adminLoginCheck()
    {
        cout << "\n\n\n\n\n\n\n\t\t\t\t\t\t\t\t\t  ~~~~Login as Admin~~~~";
        cout << "\n\n\n\t\t\t\t\t\t\t\t\t    Enter password: ";

        char ch;
        index = 0;

        while (true)
        {
            ch = _getch();

            if (ch == '\r'){
                typedPass[index] = '\0';
                break;
            }
            else if (ch == '\b'){
                if (index > 0){
                    index--;
                    cout << "\b \b";
                }
            }
            else if (index < 19){
                typedPass[index] = ch;
                index++;
                cout << '*';
            }
        }

        cout << endl;

        if (my_strcmp(adminPass, typedPass) == 0){
            adminLoginDone();
        }
        else{
            adminLoginError();
        }

        return 0;
    }

    void adminLoginDone()
    {
        carRent cr;
        cout << "\n\n\t\t\t\t\t\t\t\t\t  | Login Successful |\n\n\n\n"
             << endl;
        system("pause");
        system("cls");
        cout << "\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t\t\t\tHello Admin!!\n\n\n\n\n\n\n\n\n\n\n\n\n\n";
        system("pause");
        system("cls");
        Menu();
    }

    void adminLoginError()
    {
        cout << "\n\n\t\t\t\t\t  | Login Failed |\n\n\t\t\t\t\t | Invalid Password |\n\n\n\n\n\n"
             << endl;
        system("pause");
        system("cls");
        adminLoginCheck();
    }
};

int main()
{
    system("cls");
    system("color 2");
    while (true) {
        system("CLS");
        int typeuser;
        cout << "\n\n\n\n\n\n\n\n\n\n\n\n";
        cout << "\t\t\t\t\t\t\t\t\tYou want to login as?\n\n\n\t\t\t\t\t\t\t\t\t      1.Admin \n\t\t\t\t\t\t\t\t\t      2.User \n\n\t\t\t\t\t\t\t\t\t      Enter:";
        
        cin >> typeuser;

        if (typeuser != 1 && typeuser != 2) {
            cin.clear(); 
            cin.ignore(1000, '\n');  
            cout << "Invalid input. Please enter 1 for Admin or 2 for User." << endl;
        } else {
            system("CLS");
            if (typeuser == 1) {
                adminCheck check;
                check.adminLoginCheck();
                break;
            } else if (typeuser == 2) {
                user_menu um;
                um.user();
                break;
            }
        }
    }
    getch();
    return 0;
}

