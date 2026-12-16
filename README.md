# CipherBox – Security Engine (C++)

A console application that encrypts and decrypts text using classical ciphers.
Built as an Object Oriented Programming project in BS Computer Science at the University of Sahiwal, Pakistan.

## Features

- **Caesar Cipher**: shifts each letter by a numeric key
- **Atbash Cipher**: mirrors the alphabet (A↔Z, B↔Y, ...)
- **Vigenère Cipher**: shifts letters using a keyword
- **Rail Fence Cipher**: writes the text in a zig-zag over several "rails"
- **Cipher Chain**: stacks several ciphers; decryption runs them in reverse order
- **Steganography mode**: hides the encrypted text inside a normal-looking sentence (the first letter of each word spells the ciphertext)
- **Input validation**: rejects non-numeric keys and non-alphabetic keywords
- **History log**: saves each operation to `SecretHistory.txt`

## OOP Concepts Used

| Concept | Where |
|---|---|
| Abstraction | `Cipher` is an abstract base class with pure virtual `encrypt()` / `decrypt()` |
| Inheritance | `CaesarCipher`, `AtbashCipher`, `VigenereCipher`, `RailFenceCipher`, `SteganoCipher` derive from `Cipher` |
| Polymorphism | `CipherChain` stores `Cipher*` pointers and calls each one through the base class |
| Encapsulation | keys and rails are private members set through constructors |
| Composition | `CipherChain` is itself a `Cipher` made of other ciphers |
| File handling | `FileManager` appends results with `ofstream` |

## How to Run

    g++ -std=c++17 main.cpp -o cipherbox
    ./cipherbox

## Example

    Message : Hello World
    Caesar (key 3) → Khoor Zruog
    Decrypted      → Hello World

## Note

These are classical ciphers for learning purposes only. They are not secure for protecting real data.
The history file stores the original message in plain text, so it is intended for demonstration only.

## Author

Aminah Amin – BS Computer Science, University of Sahiwal
