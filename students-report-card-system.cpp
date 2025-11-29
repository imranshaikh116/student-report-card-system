#include<iostream>
#include <fstream>

class Student {
private:
    int rollNo;
    char name[50];
    int marks[5];
    float percentage;
    char grade;
public:
    void calculateGrade() {
        int totalMarks = 0;
        for(int i = 0; i < 5; ++i) {
            totalMarks += marks[i];
        }
        percentage = static_cast<float>(totalMarks) / 5.0f;

        if(percentage >= 90) {
            grade = 'A';
        } else if(percentage >= 80) {
            grade = 'B';
        } else if(percentage >= 70) {
            grade = 'C';
        } else if(percentage >= 60) {
            grade = 'D';
        } else {
            grade = 'F';
        }
    }
    void readData() {
        std::cout << "Enter Roll Number: ";
        std::cin >> rollNo;
        std::cin.ignore(); // To ignore the newline character after roll number input
        std::cout << "Enter Name: ";
        std::cin.getline(name, 50);
        std::cout << "Enter marks for 5 subjects: ";
        for(int i = 0; i < 5; ++i) {
            std::cin >> marks[i];
        }
        calculateGrade();
    }
    void showData() const {
        std::cout << "Roll Number: " << rollNo << std::endl;
        std::cout << "Name: " << name << std::endl;
        std::cout << "Marks: ";
        for(int i = 0; i < 5; ++i) {
            std::cout << marks[i] << " ";
        }
        std::cout << std::endl;
        std::cout << "Percentage: " << percentage << "%" << std::endl;
        std::cout << "Grade: " << grade << std::endl;
    }
    int getRollNo() const {
        return rollNo;
        // A getter function, crucial for searching/CRUD
    }
    void writeRecord() {
        std::ofstream outFile("students.dat", std::ios::binary | std::ios::app);
        outFile.write(reinterpret_cast<char*>(this), sizeof(*this));
        outFile.close();
    }
    void displayAllRecords() {
        std::ifstream inFile("students.dat", std::ios::binary);
        if(!inFile) {
            std::cout << "No records found!" << std::endl;
            return;
        }
        Student temp;
        while(inFile.read(reinterpret_cast<char*>(&temp), sizeof(temp))) {
            temp.showData();
            std::cout << "------------------------" << std::endl;
        }
        inFile.close();
    }
    void modifyRecord(int rollNo) {
        std::fstream file("students.dat", std::ios::binary | std::ios::in | std::ios::out);
        if(!file) {
            std::cout << "No records found!" << std::endl;
            return;
        }
        Student temp;
        bool found = false;
        while(file.read(reinterpret_cast<char*>(&temp), sizeof(temp))) {
            if(temp.getRollNo() == rollNo) {
                std::cout << "Current details:" << std::endl;
                temp.showData();
                std::cout << "Enter new details:" << std::endl;
                temp.readData();
                file.seekp(-static_cast<int>(sizeof(temp)), std::ios::cur);
                file.write(reinterpret_cast<char*>(&temp), sizeof(temp));
                found = true;
                break;
            }
        }
        if(!found) {
            std::cout << "Record not found!" << std::endl;
        }
        file.close();
    }
    void deleteRecord(int rollNo) {
        std::ifstream inFile("students.dat", std::ios::binary);
        if(!inFile) {
            std::cout << "No records found!" << std::endl;
            return;
        }
        std::ofstream outFile("temp.dat", std::ios::binary);
        Student temp;
        bool found = false;
        while(inFile.read(reinterpret_cast<char*>(&temp), sizeof(temp))) {
            if(temp.getRollNo() != rollNo) {
                outFile.write(reinterpret_cast<char*>(&temp), sizeof(temp));
            } else {
                found = true;
            }
        }
        inFile.close();
        outFile.close();
        std::remove("students.dat");
        std::rename("temp.dat", "students.dat");
        if(found) {
            std::cout << "Record deleted successfully!" << std::endl;
        } else {
            std::cout << "Record not found!" << std::endl;
        }
    }
};

main()
{
    int choice;
    do
    {
        int choice;
        std::cout << "1. Add Student Record" << std::endl;
        std::cout << "2. Display All Records" << std::endl;
        std::cout << "3. Modify Student Record" << std::endl;
        std::cout << "4. Delete Student Record" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        Student s;

        switch(choice) {
            case 1:
                s.readData();
                s.writeRecord();
                break;
            case 2:
                s.displayAllRecords();
                break;
            case 3: {
                int rollNo;
                std::cout << "Enter Roll Number to modify: ";
                std::cin >> rollNo;
                s.modifyRecord(rollNo);
                break;
            }
            case 4: {
                int rollNo;
                std::cout << "Enter Roll Number to delete: ";
                std::cin >> rollNo;
                s.deleteRecord(rollNo);
                break;
            }
            case 5:
                std::cout << "Exiting..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice! Please try again." << std::endl;
        }
    } while (choice != 5);
    
    return 0;
}
