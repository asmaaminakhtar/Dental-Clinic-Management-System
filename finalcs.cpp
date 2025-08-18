#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <limits>

using namespace std;

class Patient
{
public:
    string patient_name, patient_gender, patient_medical_history, dentist_name,
        appointment_date, appointment_time, treatment_name, treatment_date, treatment_description,
        patient_contact_info, staff_name, staff_gender, staff_contact_info,
        staff_address, staff_qualification, delete_appointment;
    int patient_age, edit_appointment;

    void saveProfile()
    {
        ofstream file(patient_name + "_profile.txt");
        if (file.is_open())
        {
            file << patient_name << endl;
            file << patient_age << endl;
            file << patient_gender << endl;
            file << patient_contact_info << endl;
            file << treatment_name << endl;
            file << treatment_date << endl;
            file << dentist_name << endl;
            file << treatment_description << endl;
            file.close();
            cout << "Profile saved successfully!" << endl;
        }
    }

    void loadPatientProfile()
    {
        string patient_name_to_view;
        cout << "Enter patient name: ";
        getline(cin, patient_name_to_view);

        ifstream file(patient_name_to_view + "_profile.txt");
        if (file.is_open())
        {
            getline(file, patient_name);          // Read patient name
            file >> patient_age;                  // Read age
            file.ignore();                        // To ignore the newline after age
            getline(file, patient_gender);        // Read gender
            getline(file, patient_contact_info);  // Read contact info
            getline(file, treatment_name);        // Read treatment name
            getline(file, treatment_date);        // Read treatment date
            getline(file, dentist_name);          // Read dentist name
            getline(file, treatment_description); // Read treatment description

            file.close();
            cout << "\nProfile for " << patient_name << ":\n";
            cout << "Age: " << patient_age << endl;
            cout << "Gender: " << patient_gender << endl;
            cout << "Contact Info: " << patient_contact_info << endl;
            cout << "Medical History:- " << endl;
            cout << "   Current Treatment: " << treatment_name << endl;
            cout << "   Treatment Date: " << treatment_date << endl;
            cout << "   Dentist: " << dentist_name << endl;
            cout << "   Treatment Description: " << treatment_description << endl;
        }
        else
        {
            cout << "Profile not found for " << patient_name_to_view << endl;
        }
    }

    void viewAppointments()
    {
        cout << "Enter patient name to view appointments: ";
        string name;
        cin >> name;

        string filename = name + "_appointments.txt";

        ifstream file(filename);
        if (!file)
        {
            cout << "No appointments found for " << name << endl;
            return;
        }

        string line;
        while (getline(file, line))
        {
            cout << line << endl;
        }
        file.close();
    }
};

class Staff : public Patient
{
private:
    Patient patientObj;

public:
    string staff_name, staff_gender, staff_contact_info, staff_address, staff_qualification;

    void loadPatientProfile()
    {
        cin.ignore();
        patientObj.loadPatientProfile();
    }

    void viewAppointments()
    {
        patientObj.viewAppointments();
    }

    void saveStaffProfile()
    {
        ofstream file(staff_name + "__staff_profile.txt");
        if (file.is_open())
        {
            file << staff_name << endl;
            file << staff_gender << endl;
            file << staff_contact_info << endl;
            file << staff_address << endl;
            file << staff_qualification << endl;
            file.close();
            cout << "Profile saved successfully!" << endl;
        }
    }

    void loadStaffProfile()
    {
        cin.ignore();
        string staff_name_to_view;
        cout << "Enter staff name: ";
        getline(cin, staff_name_to_view);

        ifstream file(staff_name_to_view + "_staff_profile.txt");
        if (file.is_open())
        {
            getline(file, staff_name);         // Read patient name
            getline(file, staff_gender);       // Read gender
            getline(file, staff_contact_info); // Read contact info
            getline(file, staff_address);      // Read treatment description
            getline(file, staff_qualification);

            file.close();
            cout << "\nProfile for " << staff_name << ":\n";

            cout << "Gender: " << staff_gender << endl;
            cout << "Contact Info: " << staff_contact_info << endl;
            cout << "Address: " << staff_address << endl;
            cout << "Qualification: " << staff_qualification << endl;
        }
        else
        {
            cout << "Profile not found for " << staff_name_to_view << endl;
        }
    }

    void addAppointments()
    {
        string patient_name, dentist_name, appointment_date, appointment_time;
        cin.ignore();
        cout << "Enter Patient Name: ";
        getline(cin, patient_name);

        cout << "Enter Dentist Name: ";
        getline(cin, dentist_name);

        cout << "Enter Appointment Date (DD/MM/YYYY): ";
        getline(cin, appointment_date);

        cout << "Enter Appointment Time (HH:MM AM/PM): ";
        getline(cin, appointment_time);

        ofstream file(patient_name + "_appointments.txt", ios::app);
        if (file.is_open())
        {
            file << "Dentist Name: " << dentist_name << endl;
            file << "Appointment Date: " << appointment_date << endl;
            file << "Appointment Time: " << appointment_time << endl;
            file << "------------------------------------" << endl;
            file.close();
            cout << "Appointment added successfully!" << endl;
        }
        else
        {
            cout << "Failed to open appointments file!" << endl;
        }
    }

    void editAppointments()
    {
        cin.ignore();
        string patient_name;
        cout << "Enter Patient Name to Edit Appointments: ";
        getline(cin, patient_name);

        ifstream file(patient_name + "_appointments.txt");
        if (!file)
        {
            cout << "No appointments found for " << patient_name << endl;
            return;
        }

        vector<string> full_appointments;
        string line, current_appointment;

        while (getline(file, line))
        {
            if (line == "------------------------------------")
            {
                if (!current_appointment.empty())
                {
                    full_appointments.push_back(current_appointment);
                    current_appointment.clear();
                }
            }
            else
            {
                current_appointment += line + "\n";
            }
        }

        if (!current_appointment.empty())
        {
            full_appointments.push_back(current_appointment);
        }
        file.close();

        if (full_appointments.empty())
        {
            cout << "No appointments found for " << patient_name << endl;
            return;
        }

        while (true)
        {
            // Display appointments
            cout << "\nAppointments for " << patient_name << ":\n";
            for (size_t i = 0; i < full_appointments.size(); ++i)
            {
                cout << "Appointment " << i + 1 << ":\n";
                cout << full_appointments[i] << endl;
            }

            int choice;
            cout << "\nEnter the appointment number to edit (or 0 to exit): ";
            cin >> choice;

            if (choice == 0)
            {
                cout << "Exiting without changes.\n";
                return;
            }

            if (choice < 1 || choice > full_appointments.size())
            {
                cout << "Invalid appointment number! Try again.\n";
                continue;
            }

            // Select the appointment to edit
            string &selected_appointment = full_appointments[choice - 1];

            int edit_choice;
            cout << "\nWhat do you want to edit?\n";
            cout << "1. Dentist Name\n";
            cout << "2. Appointment Date\n";
            cout << "3. Appointment Time\n";
            cout << "Enter your choice (1/2/3): ";
            cin >> edit_choice;
            cin.ignore();

            string new_value;
            switch (edit_choice)
            {
            case 1:
                cout << "Enter new Dentist Name: ";
                getline(cin, new_value);
                selected_appointment = updateField(selected_appointment, "Dentist Name", new_value);
                break;
            case 2:
                cout << "Enter new Appointment Date (DD/MM/YYYY): ";
                getline(cin, new_value);
                selected_appointment = updateField(selected_appointment, "Appointment Date", new_value);
                break;
            case 3:
                cout << "Enter new Appointment Time (HH:MM AM/PM): ";
                getline(cin, new_value);
                selected_appointment = updateField(selected_appointment, "Appointment Time", new_value);
                break;
            default:
                cout << "Invalid choice! Try again.\n";
                continue;
            }

            char save_choice;
            cout << "\nDo you want to save changes and exit? (y/n): ";
            cin >> save_choice;

            if (save_choice == 'y' || save_choice == 'Y')
            {
                ofstream outFile(patient_name + "_appointments.txt");
                if (outFile.is_open())
                {
                    for (const string &appointment : full_appointments)
                    {
                        outFile << appointment << "------------------------------------\n";
                    }
                    outFile.close();
                    cout << "Appointments updated successfully!\n";
                }
                else
                {
                    cout << "Error saving to file!\n";
                }
                return;
            }
        }
    }

    string updateField(string appointment, const string &field, const string &new_value)
    {
        size_t pos = appointment.find(field + ":");
        if (pos != string::npos)
        {
            size_t start = appointment.find(":", pos) + 2; // Skip ": " after the field name
            size_t end = appointment.find("\n", start);
            appointment.replace(start, end - start, new_value);
        }
        return appointment;
    }

    void deleteAppointments()
    {
        string patient_name;
        cin.ignore();
        cout << "Enter Patient Name to Delete Appointments: ";
        getline(cin, patient_name);

        ifstream file(patient_name + "_appointments.txt");
        if (!file)
        {
            cout << "No appointments found for " << patient_name << "!" << endl;
            return;
        }

        vector<string> full_appointments;
        string line, current_appointment;

        while (getline(file, line))
        {
            if (line == "------------------------------------")
            {
                if (!current_appointment.empty())
                {
                    full_appointments.push_back(current_appointment);
                    current_appointment.clear();
                }
            }
            else
            {
                current_appointment += line + "\n";
            }
        }

        if (!current_appointment.empty())
        {
            full_appointments.push_back(current_appointment);
        }
        file.close();

        // Display appointments
        if (full_appointments.empty())
        {
            cout << "No appointments found for " << patient_name << "!" << endl;
            return;
        }

        cout << "\nAppointments for " << patient_name << ":\n";
        for (size_t i = 0; i < full_appointments.size(); ++i)
        {
            cout << "Appointment " << i + 1 << ":\n";
            cout << full_appointments[i] << endl;
        }

        int choice;
        cout << "\nDo you want to:\n";
        cout << "1. Delete a specific appointment\n";
        cout << "2. Delete all appointments\n";
        cout << "Enter your choice (1/2): ";
        cin >> choice;

        if (choice == 1)
        {
            int app_choice;
            cout << "\nEnter the appointment number to delete: ";
            cin >> app_choice;

            if (app_choice < 1 || app_choice > full_appointments.size())
            {
                cout << "Invalid appointment number!" << endl;
                return;
            }

            full_appointments.erase(full_appointments.begin() + app_choice - 1);

            ofstream outFile(patient_name + "_appointments.txt");
            if (outFile.is_open())
            {
                for (const string &appointment : full_appointments)
                {
                    outFile << appointment << "------------------------------------\n";
                }
                outFile.close();
                cout << "Appointment deleted successfully!" << endl;
            }
            else
            {
                cout << "Error updating appointment file!" << endl;
            }
        }
        else if (choice == 2)
        {
            // Delete the entire file
            if (remove((patient_name + "_appointments.txt").c_str()) != 0)
            {
                cout << "Error deleting appointment file!" << endl;
            }
            else
            {
                cout << "All appointments for " << patient_name << " deleted successfully!" << endl;
            }
        }
        else
        {
            cout << "Invalid choice!" << endl;
        }
    }

    void addPatient()
    {
        cin.ignore();
        cout << "Enter Patient Name: ";
        getline(cin, patient_name);

        cout << "Enter Age: ";
        cin >> patient_age;
        cin.ignore();

        cout << "Enter Gender: ";
        getline(cin, patient_gender);

        cout << "Enter Contact Information: ";
        getline(cin, patient_contact_info);

        cout << "Enter Medical History:- \n";

        cout << "   Enter Treatment Name: ";
        getline(cin, treatment_name);

        cout << "   Enter Treatment Date: ";
        getline(cin, treatment_date);

        cout << "   Enter Dentist Name: ";
        getline(cin, dentist_name);

        cout << "   Enter Treatment Description: ";
        getline(cin, treatment_description);

        saveProfile();

        ofstream patientListFile("patient_list.txt", ios::app);
        if (patientListFile.is_open())
        {
            patientListFile << patient_name << endl;
            patientListFile.close();
        }
        else
        {
            cout << "Error opening staff list file!" << endl;
        }
    }

    void editPatient()
    {
        cin.ignore();
        string patient_name;
        string patient_file_name;

        cout << "Enter patient name to edit: ";
        getline(cin, patient_name);
        patient_file_name = patient_name + "_profile.txt"; 

        ifstream file(patient_file_name); 
        if (!file.is_open())
        {
            cout << "Profile not found for " << patient_name << endl;
            return;
        }

        string current_name, current_age, current_gender, current_contact_info, current_medical_history,
            current_treatment_name, current_treatment_date, current_dentist_name, current_treatment_description, new_medical_treatment_value;

        getline(file, current_name);           // Read patient name
        getline(file, current_age);            // Read age
        getline(file, current_gender);         // Read gender
        getline(file, current_contact_info);   // Read contact info
        getline(file, current_treatment_name); // Read treatment name
        getline(file, current_treatment_date); // Read treatment date
        getline(file, current_dentist_name);   // Read dentist name
        getline(file, current_treatment_description);  // Read treatment description
        file.close();

        // Display current profile
        cout << "\nCurrent profile for " << patient_name << ":\n";
        cout << "Name: " << current_name << endl;
        cout << "Age: " << current_age << endl;
        cout << "Gender: " << current_gender << endl;
        cout << "Contact Info: " << current_contact_info << endl;
        cout << "Medical History:- " << endl;
        cout << "   Treatment Name: " << current_treatment_name << endl;
        cout << "   Treatment Date: " << current_treatment_date << endl;
        cout << "   Dentist Name: " << current_dentist_name << endl;
        cout << "   Treatment Description: " << current_treatment_description << endl;

        cout << "\nWhich field would you like to edit?\n";
        cout << "1. Name\n2. Age\n3. Gender\n4. Contact Info\n5. Medical History\n Enter your choice: ";
        int choice;
        cin >> choice;
        cin.ignore(); // Clear any leftover newline character

        string new_value;
        switch (choice)
        {
        case 1:
            cout << "Enter new name: ";
            getline(cin, new_value);
            current_name = new_value; 
            break;
        case 2:
            cout << "Enter new age: ";
            getline(cin, new_value);
            current_age = new_value;
            break;
        case 3:
            cout << "Enter new gender: ";
            getline(cin, new_value);
            current_gender = new_value;
            break;
        case 4:
            cout << "Enter new contact information: ";
            getline(cin, new_value);
            current_contact_info = new_value; 
            break;
        case 5:
            cout << "What would you like to edit: ";
            cout << "\n1. Treatment name: \n2. Treatment Date: \n3. Dentist Name: \n4. Treatment Description: \n";
            int new_choice;
            cin >> new_choice;
            cin.ignore(); 

            switch (new_choice)
            {
            case 1:
                cout << "Enter new treatment name: ";
                getline(cin, new_medical_treatment_value);
                current_treatment_name = new_medical_treatment_value;
                break;
            case 2:
                cout << "Enter new treatment date: ";
                getline(cin, new_medical_treatment_value);
                current_treatment_date = new_medical_treatment_value; 
                break;
            case 3:
                cout << "Enter new dentist name: ";
                getline(cin, new_medical_treatment_value);
                current_dentist_name = new_medical_treatment_value;
                break;
            case 4:
                cout << "Enter new treatment description: ";
                getline(cin, new_medical_treatment_value);
                current_treatment_description = new_medical_treatment_value; 
                break;
            default:
                cout << "Invalid choice! No changes made.\n";
                return; 
            }
            break;

        default:
            cout << "Invalid choice! No changes made.\n";
            return; 
        }

        ofstream outFile(patient_file_name, ios::trunc); 
        if (!outFile.is_open())
        {
            cout << "Error opening file to save changes.\n";
            return;
        }

        outFile << current_name << endl;
        outFile << current_age << endl;
        outFile << current_gender << endl;
        outFile << current_contact_info << endl;
        outFile << current_treatment_name << endl;
        outFile << current_treatment_date << endl;
        outFile << current_dentist_name << endl;
        outFile << current_treatment_description << endl;

        outFile.close();

        cout << "Patient profile updated successfully!\n";

        // If the name was changed, have to rename the file
        if (choice == 1 && current_name != patient_name) 
        {
            string new_file_name = current_name + "_profile.txt";
            if (rename(patient_file_name.c_str(), new_file_name.c_str()) != 0)
            {
                perror("Error renaming file"); 
                cout << "Changes saved, but the file could not be renamed. Check file permissions or existence.\n";
            }
            else
            {
                cout << "File renamed successfully to " << new_file_name << ".\n";
                patient_name = current_name; // Update patient_name variable to the new name
            }
        }
        else
        {
            cout << "No renaming required.\n";
        }
    }

    void deletePatient()
    {
        cin.ignore();
        string patient_name;

        cout << "Enter Patient Name to delete: ";
        getline(cin, patient_name);

        if (remove((patient_name + "_profile.txt").c_str()) != 0)
        {
            cout << "Error deleting patient profile!" << endl;
        }
        else
        {
            cout << "Patient data deleted successfully!" << endl;
        }

        // Have to remove the patient name from the staff list file
        ifstream file("patient_list.txt");
        if (!file.is_open())
        {
            cout << "Unable to open patient list file!" << endl;
            return;
        }

        ofstream temp_file("temp_patient_list.txt");
        if (!temp_file.is_open())
        {
            cout << "Unable to create temporary patient list file!" << endl;
            return;
        }

        string line;
        bool found = false;

        while (getline(file, line))
        {
            if (line != patient_name)
            {
                temp_file << line << endl;
            }
            else
            {
                found = true; 
            }
        }

        file.close();
        temp_file.close();

        if (remove("patient_list.txt") != 0)
        {
            cout << "Error deleting the old patient list!" << endl;
            return;
        }

        if (rename("temp_patient_list.txt", "patient_list.txt") != 0)
        {
            cout << "Error renaming the temporary patient list!" << endl;
            return;
        }

        if (found)
        {
            cout << "Patient name removed from the list successfully!" << endl;
        }
        else
        {
            cout << "Patient name not found in the list!" << endl;
        }
    }

    void listPatients()
    {
        ifstream file("patient_list.txt");
        if (file.is_open())
        {
            string line;
            cout << "List of patients:" << endl;
            while (getline(file, line))
            {
                cout << line << endl;
            }
            file.close();
        }
        else
        {
            cout << "No patients found!" << endl;
        }
    }
};

class Admin
{
private:
    Staff staffObj; 

public:
    string staff_name, staff_gender, staff_contact_info, staff_address, staff_qualification;

    void listPatients()
    {
        staffObj.listPatients(); 
    }

    void loadPatientProfile()
    {
        //cin.ignore();
        staffObj.loadPatientProfile();
    }

    void saveStaffProfile()
    {
        staffObj.saveStaffProfile();
    }

    void loadStaffProfile()
    {
        cin.ignore();
        staffObj.loadStaffProfile();
    }

    void addStaff()
    {
        string staff_name, staff_gender, staff_contact_info, staff_address, staff_qualification;
        cin.ignore();   //newline character
        cout << "Enter Staff Name: ";
        getline(cin, staff_name);

        cout << "Enter Gender: ";
        getline(cin, staff_gender);

        cout << "Enter Contact Information: ";
        getline(cin, staff_contact_info);

        cout << "Enter Address: ";
        getline(cin, staff_address);

        cout << "Enter Qualification: ";
        getline(cin, staff_qualification);

        ofstream file(staff_name + "_staff_profile.txt");
        if (file.is_open())
        {
            file << staff_name << endl;
            file << staff_gender << endl;
            file << staff_contact_info << endl;
            file << staff_address << endl;
            file << staff_qualification << endl;
            file.close();
            cout << "Staff added successfully!" << endl;
        }
        else
        {
            cout << "Error adding staff!" << endl;
        }

        ofstream staffListFile("staff_list.txt", ios::app);
        if (staffListFile.is_open())
        {
            staffListFile << staff_name << endl;
            staffListFile.close();
        }
        else
        {
            cout << "Error opening staff list file!" << endl;
        }
    }

    void removeStaff()
    {
        string staff_name;
        cin.ignore();
        cout << "Enter Staff Name to delete: ";
        getline(cin, staff_name);

        if (remove((staff_name + "_staff_profile.txt").c_str()) != 0)
        {
            cout << "Error deleting staff profile!" << endl;
        }
        else
        {
            cout << "Staff data deleted successfully!" << endl;
        }

        ifstream file("staff_list.txt");
        if (!file.is_open())
        {
            cout << "Unable to open staff list file!" << endl;
            return;
        }

        ofstream temp_file("temp_staff_list.txt");
        if (!temp_file.is_open())
        {
            cout << "Unable to create temporary staff list file!" << endl;
            return;
        }

        string line;
        bool found = false;

        while (getline(file, line))
        {
            if (line != staff_name)
            {
                temp_file << line << endl;
            }
            else
            {
                found = true; 
            }
        }

        file.close();
        temp_file.close();

        if (remove("staff_list.txt") != 0)
        {
            cout << "Error deleting the old staff list!" << endl;
            return;
        }

        if (rename("temp_staff_list.txt", "staff_list.txt") != 0)
        {
            cout << "Error renaming the temporary staff list!" << endl;
            return;
        }

        if (found)
        {
            cout << "Staff name removed from the list successfully!" << endl;
        }
        else
        {
            cout << "Staff name not found in the list!" << endl;
        }
    }

    void editStaff()
    {
        string original_staff_name; 
        string staff_file_name;     
        cin.ignore();
        cout << "Enter staff name to edit: ";
        getline(cin, staff_name);
        staff_file_name = staff_name + "_staff_profile.txt"; 

        ifstream file(staff_file_name); 
        if (!file.is_open())
        {
            cout << "Profile not found for " << staff_name << endl;
            return;
        }

        string line;
        string current_name, current_gender, current_contact_info, current_address, current_qualification;

        getline(file, current_name);          // Read staff name
        getline(file, current_gender);        // Read gender
        getline(file, current_contact_info);  // Read contact info
        getline(file, current_address);       // Read address
        getline(file, current_qualification); // Read qualification
        file.close();

        // Display current profile
        cout << "\nCurrent profile for " << staff_name << ":\n";
        cout << "Name: " << current_name << endl;
        cout << "Gender: " << current_gender << endl;
        cout << "Contact Number: " << current_contact_info << endl;
        cout << "Email Address: " << current_address << endl;
        cout << "Qualification: " << current_qualification << endl;

        // Ask which field to edit
        cout << "\nWhich field would you like to edit?\n";
        cout << "1. Name\n2. Gender\n3. Contact Number\n4. Email Address\n5. Qualification\n";
        int choice;
        cin >> choice;
        cin.ignore(); 

        string new_value;
        switch (choice)
        {
        case 1:
            cout << "Enter new name: ";
            getline(cin, new_value);
            current_name = new_value; 
            break;
        case 2:
            cout << "Enter new gender: ";
            getline(cin, new_value);
            current_gender = new_value; 
            break;
        case 3:
            cout << "Enter new contact information: ";
            getline(cin, new_value);
            current_contact_info = new_value; // Update contact info
            break;
        case 4:
            cout << "Enter new email address: ";
            getline(cin, new_value);
            current_address = new_value; // Update address
            break;
        case 5:
            cout << "Enter new qualification: ";
            getline(cin, new_value);
            current_qualification = new_value; // Update qualification
            break;
        default:
            cout << "Invalid choice! No changes made.\n";
            return; // Exit if invalid choice
        }

        // After editing, we need to save the changes back to the file
        ofstream outFile(staff_file_name, ios::trunc); // Open file for overwriting
        if (!outFile.is_open())
        {
            cout << "Error opening file to save changes.\n";
            return;
        }

        // Write the updated profile back to the file
        outFile << current_name << endl;
        outFile << current_gender << endl;
        outFile << current_contact_info << endl;
        outFile << current_address << endl;
        outFile << current_qualification << endl;
        outFile.close();

        cout << "Staff profile updated successfully!\n";

        // If the name was changed, rename the file accordingly
        if (choice == 1 && current_name != staff_name) // If name was edited
        {
            string new_file_name = current_name + "_staff_profile.txt";
            if (rename(staff_file_name.c_str(), new_file_name.c_str()) != 0)
            {
                perror("Error renaming file"); // Output error message
                cout << "Changes saved, but the file could not be renamed. Check file permissions or existence.\n";
            }
            else
            {
                cout << "File renamed successfully to " << new_file_name << ".\n";
                staff_name = current_name; // Update staff_name variable to the new name
            }
        }
        else
        {
            cout << "No renaming required.\n";
        }
    }

    // Function to list all staff members
    void listStaff()
    {
        ifstream file("staff_list.txt");
        if (file.is_open())
        {
            string line;
            cout << "List of Staff:\n";
            while (getline(file, line))
            {
                cout << line << endl;
            }
            file.close();
        }
        else
        {
            cout << "No staff found or unable to open the staff list file!" << endl;
        }
    }
};

bool authenticate(const string &userType, const string &username, const string &password)
{
    // Here, you would typically check from a file or database for real authentication.
    // For simplicity, we'll hardcode some username/password pairs for each user type.
    if (userType == "admin" && username == "admin" && password == "adminpass")
    {
        return true;
    }
    else if (userType == "staff" && username == "staff" && password == "staffpass")
    {
        return true;
    }
    else if (userType == "patient" && username == "patient" && password == "patientpass")
    {
        return true;
    }
    return false;
}

int main()
{
    Staff staff;
    Admin admin;
    Patient patient;
    int choice, userChoice;
    string username, password, userType;


    // Main menu
    cout << "---- Dental Clinic Database ----\n";
    cout << "1. Admin\n";
    cout << "2. Staff\n";
    cout << "3. Patient\n";
    cout << "4. Exit\n";

    do {
        cout << "Select your role (1-4): ";
        cin >> userChoice;

        if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear invalid input
        cout << "Invalid input. Please enter a valid integer.\n";
    }
    else if (userChoice < 1 || userChoice > 4) 
    {
        cout << "Invalid choice. Please select a number between 1 and 4.\n";
    } 
    else 
    {
        break; // Valid input
    }
    } while (true);

        
        if (userChoice == 4)
        {
            cout << "Goodbye!" << endl;
            return 0; // Exit the program
        }

        // Ask for username and password based on role selected
        if (userChoice == 1)
        {
            userType = "admin";
        }
        else if (userChoice == 2)
        {
            userType = "staff";
        }
        else if (userChoice == 3)
        {
            userType = "patient";
        }

        cin.ignore(); // Clear the newline from input 

        while(true)
        {
            // while(true)
            // {
            cout << "Enter username: "; 
            getline(cin, username);
            //     if(username != "patient" || username != "staff" || username != "admin")
            //     {
            //         cout << "Invalid username, please try again!" << endl;
            //     }
            //     else
            //     {
            //         break;
            //     }
            // }
            // while(true)
            // {
            cout << "Enter password: "; 
            getline(cin, password);
            //     if(username != "patientpass" || username != "staffpass" || username != "adminpass")
            //     {
            //         cout << "Invalid password, please try again!" << endl;
            //     }
            //     else
            //     {
            //         break;
            //     }
            // }

            // Authenticate the user
            if (authenticate(userType, username, password))
            {
                cout << "Login successful!\n";
                break;
            }
            else 
            {
                cout << "Wrong credentials, please try again!" << endl;
            }
        }

        // Once logged in, show the appropriate menu based on role
        while (true)
        {
            if (userType == "admin")
            {
                cout << "\nAdmin Menu:\n";
                cout << "1. List Patients\n";
                cout << "2. View Patient Profile\n";
                cout << "3. Add Staff\n";
                cout << "4. Remove Staff\n";
                cout << "5. Edit Staff\n";
                cout << "6. List Staff\n";
                cout << "7. View Staff Profile\n";
                cout << "8. Exit\n";
                //cin.ignore(); // To clear the newline character

                do 
                {
                    
                    cout << "Enter your choice: ";
                    cin >> choice;
                    // if (cin.fail())
                    // {
                    //     cin.clear();
                    //     cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear invalid input
                    //     cout << "Invalid input. Please enter a valid integer.\n";
                    // }
                    if (choice < 1 || choice > 8) 
                    {
                        cout << "Invalid choice. Please select a number between 1 and 8.\n";
                    } 
                    else 
                    {
                        break; // Valid input
                    }
                } while (true);

                switch (choice)
                {
                case 1:
                    admin.listPatients();
                    break;
                case 2:
                    admin.loadPatientProfile();
                    break;
                case 3:
                    admin.addStaff();
                    break;
                case 4:
                    admin.removeStaff();
                    break;
                case 5:
                    admin.editStaff();
                    break;
                case 6:
                    admin.listStaff();
                    break;
                case 7:
                    admin.loadStaffProfile();
                    break;
                case 8:
                    cout << "Goodbye, Admin!" << endl;
                    return 0;
                }
            }
            else if (userType == "staff")
            {
                cout << "\nStaff Menu:\n";
                cout << "1. Add Patient\n";
                cout << "2. Edit Patient\n";
                cout << "3. Delete Patient\n";
                cout << "4. Add Appointment\n";
                cout << "5. Edit Appointment\n";
                cout << "6. Delete Appointment\n";
                cout << "7. View Appointment\n";
                cout << "8. List Patients\n";
                cout << "9. View Patient Profile\n";
                cout << "10. View Staff Profile\n";
                cout << "11. Exit\n";
            
                //cin.ignore(); // To clear the newline character

                do 
                {
                    cout << "Enter your choice: ";
                    cin >> choice;
                    // if (cin.fail())
                    // {
                    //     cin.clear();
                    //     cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear invalid input
                    //     cout << "Invalid input. Please enter a valid integer.\n";
                    // }
                    if (choice < 1 || choice > 11) 
                    {
                        cout << "Invalid choice. Please select a number between 1 and 11.\n";
                    } 
                    else 
                    {
                        break; // Valid input
                    }
                } while (true);

                switch (choice)
                {
                case 1:
                    staff.addPatient();
                    break;
                case 2:
                    staff.editPatient();
                    break;
                case 3:
                    staff.deletePatient();
                    break;
                case 4:
                    staff.addAppointments();
                    break;
                case 5:
                    staff.editAppointments();
                    break;
                case 6:
                    staff.deleteAppointments();
                    break;
                case 7:
                    staff.viewAppointments();
                    break;
                case 8:
                    staff.listPatients();
                    break;
                case 9:
                    staff.loadPatientProfile();
                    break;
                case 10:
                    staff.loadStaffProfile();
                    break;
                case 11:
                    cout << "Goodbye, Staff!" << endl;
                    return 0;
                }
            }
            else if (userType == "patient")
            {
                cout << "\nPatient Menu:\n";
                cout << "1. View Profile\n";
                cout << "2. View Appointments\n";
                cout << "3. Exit\n";
                // cout << "Enter your choice: ";
                // cin >> choice;
                //cin.ignore(); // To clear the newline character

                do 
                {
                    cout << "Enter your choice: ";
                    cin >> choice;
                    // if (cin.fail())
                    // {
                    //     cin.clear();
                    //     cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear invalid input
                    //     cout << "Invalid input. Please enter a valid integer.\n";
                    // }
                    cin.ignore();
                    if (choice < 1 || choice > 3) 
                    {
                        cout << "Invalid choice. Please select a number between 1 and 3.\n";
                    } 
                    else 
                    {
                        break; // Valid input
                    }
                } while (true);

                switch (choice)
                {
                case 1:
                    patient.loadPatientProfile();
                    break;
                case 2:
                    patient.viewAppointments();
                    break;
                case 3:
                    cout << "Goodbye, Patient!" << endl;
                    return 0;
                }
            }
        }
    }

