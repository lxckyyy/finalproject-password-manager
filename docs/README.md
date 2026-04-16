# Final Project

This project is a password manager built in C++ with wxWidgets on macOS.

## Project Structure

- `src/app`: application controller and flow
- `src/ui`: windows and dialogs
- `src/models`: object-oriented data models
- `src/security`: encryption classes
- `src/storage`: file save and load logic
- `src/utils`: validation helpers
- `data`: saved vault file
- `docs`: project documentation

## OOP Concepts Used

- Abstraction: `Cipher` and `CryptoManager`
- Encapsulation: `PasswordEntry`
- Inheritance: `PasswordEntry` inherits from `VaultItem`
- Polymorphism: `SimpleShiftCipher` overrides `Cipher` methods

## Build

```bash
mkdir -p build
cd build
cmake ..
cmake --build .
```
