# 🦷 Dental Clinic Management System

## 📌 Overview
This is a **C++ console-based application** designed for managing the core operations of a dental clinic.  
It supports **role-based access** for Admins, Staff, and Patients, and allows managing **patients, appointments, and staff profiles**, all using file storage.

---

## ✨ Features

### 👨‍⚕️ Admin
- View list of all patients and their profiles
- Add, edit, and delete staff profiles
- View list of all staff members

### 🧑‍💼 Staff
- Add, edit, delete patient profiles
- Schedule, edit, or delete appointments
- View patient and appointment details
- View staff profile

### 🧑‍🦱 Patient
- View personal profile
- View appointment history

---

## 🔐 Login Credentials (for testing)

| Role    | Username | Password     |
|---------|----------|--------------|
| Admin   | `admin`  | `adminpass`  |
| Staff   | `staff`  | `staffpass`  |
| Patient | `patient`| `patientpass`|

---

## 🛠️ Technologies Used
- **Language:** C++
- **Concepts:**  
  - OOP (classes & inheritance)  
  - File Handling  
  - Vectors & Strings  
  - Authentication system  
  - Console UI

---

## 📁 File Handling
- Patient profiles are stored as: `PatientName_profile.txt`  
- Staff profiles: `StaffName_staff_profile.txt`  
- Appointments: `PatientName_appointments.txt`  
- Lists: `patient_list.txt`, `staff_list.txt`

---

## 🚀 How to Run

1. Clone the repo:
```bash
git clone https://github.com/yourusername/Dental-Clinic-Management-System.git
cd Dental-Clinic-Management-System
```
2. Compile the program (Linux/Mac):
```bash
g++ finalcs.cpp -o clinic
```
Run:
```bash
./clinic
```
For Windows:
```bash
g++ finalcs.cpp -o clinic.exe
```
Run:
```bash
clinic.exe
```
