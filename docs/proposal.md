# Proposal

## Project Title

VaultExplorer Pro: A Password Manager Built with C++ and wxWidgets

## Project Overview

This project is a desktop password manager developed in C++ using the wxWidgets library on macOS. The main goal of the application is to store account credentials in a structured interface and protect them behind a master password. The program is designed as a final project that demonstrates object-oriented programming, graphical user interface development, and basic data protection concepts.

## Problem Statement

Many users reuse passwords or store them in unsafe places such as notebooks, notes apps, or plain text files. This creates security and organization problems. A password manager helps solve this issue by keeping login information in one place and restricting access through a single master password.

## Project Goals

- Create a desktop password manager with a clean graphical interface
- Organize passwords by category such as social media, finances, and school
- Protect access to the vault with a master password popup window
- Demonstrate the four pillars of object-oriented programming in C++
- Save encrypted password data to a local file

## Main Features

- Master password login before the vault opens
- Tree-based navigation for account categories
- Password details panel with account name, username, website, and notes
- Encrypted password storage using a simple shift cipher
- Button to reveal the decrypted password
- Local file storage using `data/vault.dat`

## Technologies Used

- C++
- wxWidgets
- Visual Studio Code
- CMake
- macOS

## Why This Project Was Chosen

This project combines security, desktop GUI programming, and object-oriented design in a practical way. A password manager is easy to explain, useful in real life, and provides a strong example of how C++ classes can work together in a complete application.

## Expected Outcome

The final result will be a working desktop application that allows a user to open a password vault, browse stored accounts, and reveal saved passwords only after entering the correct master password. The program will also serve as a demonstration of abstraction, encapsulation, inheritance, and polymorphism in a realistic C++ project.
