# Final Report

## Project Summary

This final project is a desktop password manager named VaultExplorer Pro, developed in C++ with wxWidgets on macOS. The purpose of the project was to design a secure and organized application for storing account credentials while demonstrating the four pillars of object-oriented programming.

## Objectives Completed

- Built a graphical desktop application using wxWidgets
- Organized saved accounts into categories
- Stored encrypted passwords in a local vault file
- Added a master password popup before opening the vault
- Demonstrated abstraction, encapsulation, inheritance, and polymorphism in C++
- Structured the project into multiple folders and classes for better organization

## Features Implemented

- Master password dialog on startup
- Password vault tree with categories
- Details panel showing username, website, notes, and cipher type
- Encrypted password storage
- Reveal button to display the decrypted password
- Local persistence using `data/vault.dat`
- CMake-based project build setup

## How the Program Works

When the program starts, the user must enter the correct master password to access the vault. After successful login, the main window opens and displays stored password entries grouped by category. When the user selects an entry, the right panel shows the stored information. The password is saved in encrypted form, and the user can choose to reveal the decrypted version by pressing a button.

## OOP Concepts Used

### Abstraction

The `Cipher` class defines the behavior of an encryption system without exposing internal details.

### Encapsulation

The `PasswordEntry` class protects internal data by storing fields privately and exposing getter methods.

### Inheritance

The `PasswordEntry` class inherits from `VaultItem`, reusing shared account information.

### Polymorphism

The `SimpleShiftCipher` class overrides virtual methods from `Cipher`, allowing the program to use a shared interface with different implementations.

## Challenges Faced

- Moving from a single-file program to a structured multi-file project
- Configuring the project to build correctly in Visual Studio Code
- Organizing the GUI logic separately from storage and encryption logic
- Making the project presentation-ready while keeping the code understandable

## What I Learned

This project helped strengthen my understanding of object-oriented programming in C++, especially how the four OOP concepts are applied in a real application. I also learned more about GUI programming with wxWidgets, file-based storage, project structure, and build configuration using CMake.

## Future Improvements

- Add forms for creating, editing, and deleting password entries
- Improve encryption with a stronger real-world algorithm
- Add password strength indicators
- Add search and filtering features
- Support exporting and importing encrypted data

## Conclusion

The final result is a working desktop password manager that successfully demonstrates object-oriented design, GUI development, and basic password protection. The project meets its main goals and provides a strong example of how C++ can be used to build a complete application with both practical and academic value.
