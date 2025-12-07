# 🎓 Student Management System

A comprehensive Student Management System built in C with role-based access control.

## Features

- **Add New Student** - Add student records with ID, Name, Age, Branch, and CGPA
- **Display All Records** - View all student records in a formatted table
- **Search Record** - Search for a student by ID
- **Update Student Details** - Modify existing student information
- **Delete Student Record** - Remove a student from the system
- **Role-Based Access Control** - Different menus for Admin, Staff, User, and Guest

## Role Permissions

| Feature | Admin | Staff | User | Guest |
|---------|-------|-------|------|-------|
| Add New Student | ✅ | ✅ | ❌ | ❌ |
| Display All Records | ✅ | ✅ | ✅ | ✅ |
| Search Record | ✅ | ✅ | ✅ | ❌ |
| Update Student | ✅ | ✅ | ❌ | ❌ |
| Delete Student | ✅ | ❌ | ❌ | ❌ |

## Default Login Credentials

| Username | Password | Role |
|----------|----------|------|
| admin | admin123 | Admin |
| staff | staff123 | Staff |
| user | user123 | User |
| guest | guest123 | Guest |

## How to Compile and Run

```bash
# Compile
gcc student_management.c -o student_management

# Run
./student_management
```

## Files

- `student_management.c` - Main source code
- `credentials.txt` - Login credentials file
- `students.txt` - Student records database

## Technologies Used

- C Programming Language
- File Handling for data persistence

## Author

Created with ❤️
