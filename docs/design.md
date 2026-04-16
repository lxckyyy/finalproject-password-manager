# Design

## System Design Overview

The application is organized into multiple folders so that each part of the program has a clear responsibility. This makes the code easier to maintain, easier to explain during a presentation, and better aligned with object-oriented programming principles.

## Folder Structure

- `src/main.cpp`: application entry point
- `src/app`: application control and startup flow
- `src/ui`: graphical user interface windows and dialogs
- `src/models`: core object-oriented data models
- `src/security`: encryption-related classes
- `src/storage`: file read and write logic
- `src/utils`: helper validation logic
- `data`: persistent vault data file
- `docs`: project documentation

## Class Design

### `AppController`

`AppController` coordinates the main behavior of the program. It handles:

- creating the main window
- validating the master password
- loading sample data and saved data
- passing encrypted and decrypted password values between components

This class acts as the bridge between the interface and the underlying data.

### `VaultItem`

`VaultItem` is the base class for vault-related objects. It stores shared information such as category and account name. It is used to demonstrate inheritance.

### `PasswordEntry`

`PasswordEntry` inherits from `VaultItem` and represents one stored account in the vault. It contains:

- category
- account name
- username
- encrypted password
- website
- notes

This class demonstrates encapsulation because the data members are kept private and accessed through getter methods.

### `Cipher`

`Cipher` is an abstract base class that defines the behavior of an encryption system. It includes virtual functions for:

- encrypting data
- decrypting data
- returning the cipher name

This class demonstrates abstraction.

### `SimpleShiftCipher`

`SimpleShiftCipher` inherits from `Cipher` and implements the encryption and decryption methods by shifting each character by two positions. This class demonstrates polymorphism because it overrides virtual methods from the base class.

### `CryptoManager`

`CryptoManager` owns a `Cipher` object and provides a simpler interface for the rest of the app. It allows the program to encrypt and decrypt strings without exposing the low-level cipher details to the UI.

### `VaultStorage`

`VaultStorage` is responsible for saving and loading entries from the file `data/vault.dat`. Each line in the file stores one record using a delimiter-based format.

### `VaultView`

`VaultView` is the main application window. It includes:

- a left-side tree for categories and accounts
- a right-side details panel
- a button to show the decrypted password
- a status bar for user feedback

### `LoginView`

`LoginView` is a popup dialog that asks for the master password before the user can access the vault. If the password is incorrect, access is denied and the user must try again.

### `EntryFormView`

`EntryFormView` is a prepared dialog for future extension. It can be used to support creating new password entries through a form.

## Data Flow

1. The program starts in `main.cpp`
2. `AppController` is created
3. `LoginView` prompts the user for the master password
4. If the password is correct, `VaultView` opens
5. `AppController` loads entries from `data/vault.dat`
6. The user selects an entry from the tree
7. `VaultView` requests decrypted or encrypted data from `AppController`
8. The selected password details are shown on the right panel

## OOP Concepts Demonstrated

### Abstraction

The `Cipher` class hides the exact details of encryption behind a shared interface.

### Encapsulation

`PasswordEntry` stores account data privately and exposes controlled access through getter methods.

### Inheritance

`PasswordEntry` inherits common fields and behavior from `VaultItem`.

### Polymorphism

`SimpleShiftCipher` overrides the virtual methods defined in `Cipher`.

## Security Design Note

The current version uses a simple shift cipher for educational demonstration. This is not production-grade encryption, but it is appropriate for showing class relationships, encryption flow, and basic password protection in an academic project.

## Build and Execution

The project uses CMake for building:

```bash
cmake -S . -B build
cmake --build build
```

The compiled application can then be launched from the `build` folder.
