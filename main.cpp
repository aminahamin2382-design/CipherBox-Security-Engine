#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <limits>
#include <cctype>
using namespace std;

// ==========================================
// UTILITY 1: NUMBER GUARD
// ==========================================
int getValidNumber(string prompt) {
    int num;
    while (true) {
        cout << prompt;
        cin >> num;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[!] Error: Invalid Input. Please enter a NUMBER." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return num;
        }
    }
}

// ==========================================
// UTILITY 2: ALPHABET GUARD
// ==========================================
string getValidKeyword(string prompt) {
    string word;
    while (true) {
        cout << prompt;
        getline(cin, word);
        bool isValid = true;
        if (word.empty()) isValid = false;
        for (int i = 0; i < word.length(); i++) {
            if (!isalpha(word[i])) {
                isValid = false;
                break;
            }
        }
        if (isValid) return word;
        else cout << "[!] Error: Please enter ALPHABETS only (No numbers or spaces)." << endl;
    }
}

// ==========================================
// 1. ABSTRACT BASE CLASS
// ==========================================
class Cipher {
public:
    virtual string encrypt(string text) = 0;
    virtual string decrypt(string text) = 0;
    virtual ~Cipher() {}
};

// ==========================================
// 2. CAESAR CIPHER
// ==========================================
class CaesarCipher : public Cipher {
private:
    int key;
public:
    CaesarCipher(int k) { key = k % 26; }

    string encrypt(string text) {
        string secret = "";
        for (int i = 0; i < text.length(); i++) {
            char c = text[i];
            if (c >= 'A' && c <= 'Z') secret += char(int(c - 'A' + key) % 26 + 'A');
            else if (c >= 'a' && c <= 'z') secret += char(int(c - 'a' + key) % 26 + 'a');
            else secret += c;
        }
        return secret;
    }

    string decrypt(string text) {
        string original = "";
        for (int i = 0; i < text.length(); i++) {
            char c = text[i];
            if (c >= 'A' && c <= 'Z') original += char((int(c - 'A' - key) % 26 + 26) % 26 + 'A');
            else if (c >= 'a' && c <= 'z') original += char((int(c - 'a' - key) % 26 + 26) % 26 + 'a');
            else original += c;
        }
        return original;
    }
};

// ==========================================
// 3. ATBASH CIPHER
// ==========================================
class AtbashCipher : public Cipher {
public:
    string encrypt(string text) {
        string secret = "";
        for (int i = 0; i < text.length(); i++) {
            char c = text[i];
            if (c >= 'A' && c <= 'Z') secret += 'Z' - (c - 'A');
            else if (c >= 'a' && c <= 'z') secret += 'z' - (c - 'a');
            else secret += c;
        }
        return secret;
    }

    string decrypt(string text) { return encrypt(text); }
};

// ==========================================
// 4. VIGENERE CIPHER
// ==========================================
class VigenereCipher : public Cipher {
private:
    string key;
public:
    VigenereCipher(string k) {
        key = k;
        for (int i = 0; i < key.length(); i++) key[i] = toupper(key[i]);
    }

    string encrypt(string text) {
        string secret = "";
        int j = 0;
        for (int i = 0; i < text.length(); i++) {
            char c = text[i];
            if (c >= 'A' && c <= 'Z') {
                secret += ((c - 'A') + (key[j] - 'A')) % 26 + 'A';
                j = (j + 1) % key.length();
            } else if (c >= 'a' && c <= 'z') {
                secret += ((c - 'a') + (key[j] - 'A')) % 26 + 'a';
                j = (j + 1) % key.length();
            } else secret += c;
        }
        return secret;
    }

    string decrypt(string text) {
        string original = "";
        int j = 0;
        for (int i = 0; i < text.length(); i++) {
            char c = text[i];
            if (c >= 'A' && c <= 'Z') {
                original += ((c - 'A') - (key[j] - 'A') + 26) % 26 + 'A';
                j = (j + 1) % key.length();
            } else if (c >= 'a' && c <= 'z') {
                original += ((c - 'a') - (key[j] - 'A') + 26) % 26 + 'a';
                j = (j + 1) % key.length();
            } else original += c;
        }
        return original;
    }
};

// ==========================================
// 5. RAIL FENCE CIPHER
// ==========================================
class RailFenceCipher : public Cipher {
private:
    int rails;
public:
    RailFenceCipher(int r) { rails = (r > 1) ? r : 2; }

    string encrypt(string text) {
        vector<string> rail(rails, "");
        int row = 0;
        bool down = false;
        for (int i = 0; i < text.length(); i++) {
            rail[row] += text[i];
            if (row == 0 || row == rails - 1) down = !down;
            row += down ? 1 : -1;
        }
        string secret = "";
        for (int i = 0; i < rails; i++) secret += rail[i];
        return secret;
    }

    string decrypt(string text) {
        int len = text.length();
        vector<vector<char>> rail(rails, vector<char>(len, '\n'));
        bool down = false;
        int row = 0, col = 0;
        for (int i = 0; i < len; i++) {
            if (row == 0 || row == rails - 1) down = !down;
            rail[row][col++] = '*';
            row += down ? 1 : -1;
        }
        int index = 0;
        for (int i = 0; i < rails; i++)
            for (int j = 0; j < len; j++)
                if (rail[i][j] == '*' && index < len) rail[i][j] = text[index++];
        string original = "";
        row = 0; col = 0; down = false;
        for (int i = 0; i < len; i++) {
            if (row == 0 || row == rails - 1) down = !down;
            original += rail[row][col++];
            row += down ? 1 : -1;
        }
        return original;
    }
};

// ==========================================
// 6. CIPHER CHAIN
// ==========================================
class CipherChain : public Cipher {
private:
    vector<Cipher*> chain;
public:
    void addCipher(Cipher* c) { chain.push_back(c); }

    string encrypt(string text) {
        string result = text;
        for (int i = 0; i < chain.size(); i++) result = chain[i]->encrypt(result);
        return result;
    }

    string decrypt(string text) {
        string result = text;
        for (int i = chain.size() - 1; i >= 0; i--) result = chain[i]->decrypt(result);
        return result;
    }

    ~CipherChain() {
        for (int i = 0; i < chain.size(); i++) delete chain[i];
    }
};

// ==========================================
// 7. STEGANOGRAPHY CIPHER
// ==========================================
class SteganoCipher : public Cipher {
private:
    string wordBank[26] = {
        "Alpha",   "Bravo",   "Central", "Delta",   "Every",
        "Forward", "General", "Heavy",   "Inside",  "Journey",
        "Kilo",    "Local",   "Morning", "Network", "Orange",
        "Purple",  "Quickly", "Random",  "Simple",  "Tiger",
        "Under",   "Virtual", "Western", "Xenon",   "Yellow",
        "Zeta"
    };

public:
    // Hides encrypted text inside a normal-looking sentence
    string encrypt(string text) {
        string sentence = "";
        for (int i = 0; i < text.length(); i++) {
            char c = text[i];
            if (c >= 'A' && c <= 'Z') {
                sentence += wordBank[c - 'A'];
            } else if (c >= 'a' && c <= 'z') {
                string w = wordBank[c - 'a'];
                w[0] = tolower(w[0]);
                sentence += w;
            } else if (c == ' ') {
                sentence += ".";
            } else {
                sentence += c;
            }
            if (i < text.length() - 1) sentence += " ";
        }
        return sentence;
    }

    // Recovers encrypted text by reading first letter of each word
    string decrypt(string text) {
        string recovered = "";
        bool newWord = true;
        for (int i = 0; i < text.length(); i++) {
            char c = text[i];
            if (c == '.') {
                recovered += ' ';
                newWord = true;
            } else if (c == ' ') {
                newWord = true;
            } else if (newWord) {
                recovered += c;
                newWord = false;
            }
        }
        return recovered;
    }
};

// ==========================================
// 8. FILE MANAGER
// ==========================================
class FileManager {
public:
    void saveHistory(string lockName, string original, string locked) {
        ofstream file("SecretHistory.txt", ios::app);
        if (file.is_open()) {
            file << "Lock Used  : " << lockName << endl;
            file << "Original   : " << original << endl;
            file << "Encrypted  : " << locked   << endl;
            file << "-----------------------------------" << endl;
            file.close();
        }
    }
};

// ==========================================
// HELPER: Build Cipher Chain
// ==========================================
void buildChain(CipherChain &myChain) {
    int numLocks = getValidNumber("How many ciphers do you want to chain? (e.g., 2): ");
    for (int i = 0; i < numLocks; i++) {
        cout << "\nSelect Cipher " << i + 1 << ":" << endl;
        cout << "  [1] Caesar   [2] Atbash   [3] Vigenere   [4] Rail Fence" << endl;
        int lockType = getValidNumber("Choice: ");
        if (lockType == 1) {
            int k = getValidNumber("Enter Caesar Key (e.g., 3): ");
            myChain.addCipher(new CaesarCipher(k));
        } else if (lockType == 2) {
            myChain.addCipher(new AtbashCipher());
        } else if (lockType == 3) {
            string k = getValidKeyword("Enter Vigenere Keyword (alphabets only): ");
            myChain.addCipher(new VigenereCipher(k));
        } else if (lockType == 4) {
            int r = getValidNumber("Enter number of Rails (e.g., 3): ");
            myChain.addCipher(new RailFenceCipher(r));
        } else {
            cout << "[!] Invalid selection. Skipping this cipher." << endl;
        }
    }
}

// ==========================================
// 9. MAIN FUNCTION
// ==========================================
int main() {
    int choice;
    string text;
    FileManager fileSys;

    while (true) {
        cout << "\n=========================================" << endl;
        cout << "              CIPHERBOX                  " << endl;
        cout << "       Ultimate Security Engine          " << endl;
        cout << "=========================================" << endl;
        cout << "  [1]  Caesar Cipher"                      << endl;
        cout << "  [2]  Atbash Cipher"                      << endl;
        cout << "  [3]  Vigenere Cipher"                    << endl;
        cout << "  [4]  Rail Fence Cipher"                  << endl;
        cout << "  [5]  Cipher Chain  (Stack multiple!)"    << endl;
        cout << "  [6]  Steganography (Hide in sentence!)"  << endl;
        cout << "  [0]  Exit"                               << endl;
        cout << "=========================================" << endl;

        choice = getValidNumber("Enter your choice (0-6): ");

        if (choice == 0) {
            cout << "\nExiting CipherBox. Goodbye!" << endl;
            break;
        }

        if (choice < 1 || choice > 6) {
            cout << "[!] Invalid choice. Please select between 0 and 6." << endl;
            continue;
        }

        cout << "\nEnter your Secret Message: ";
        getline(cin, text);

        cout << "\n--- RESULTS ---" << endl;

        // ── CAESAR ───────────────────────────────────────
        if (choice == 1) {
            int key = getValidNumber("Enter Shift Key (e.g., 3): ");
            CaesarCipher lock(key);
            string enc = lock.encrypt(text);
            cout << "[ENCRYPTED] : " << enc              << endl;
            cout << "[DECRYPTED] : " << lock.decrypt(enc) << endl;
            fileSys.saveHistory("Caesar Cipher (Key: " + to_string(key) + ")", text, enc);
        }

        // ── ATBASH ───────────────────────────────────────
        else if (choice == 2) {
            AtbashCipher lock;
            string enc = lock.encrypt(text);
            cout << "[ENCRYPTED] : " << enc              << endl;
            cout << "[DECRYPTED] : " << lock.decrypt(enc) << endl;
            fileSys.saveHistory("Atbash Cipher", text, enc);
        }

        // ── VIGENERE ─────────────────────────────────────
        else if (choice == 3) {
            string key = getValidKeyword("Enter Keyword (alphabets only, e.g., SECRET): ");
            VigenereCipher lock(key);
            string enc = lock.encrypt(text);
            cout << "[ENCRYPTED] : " << enc              << endl;
            cout << "[DECRYPTED] : " << lock.decrypt(enc) << endl;
            fileSys.saveHistory("Vigenere Cipher (Key: " + key + ")", text, enc);
        }

        // ── RAIL FENCE ───────────────────────────────────
        else if (choice == 4) {
            int rails = getValidNumber("Enter number of Rails (e.g., 3): ");
            RailFenceCipher lock(rails);
            string enc = lock.encrypt(text);
            cout << "[ENCRYPTED] : " << enc              << endl;
            cout << "[DECRYPTED] : " << lock.decrypt(enc) << endl;
            fileSys.saveHistory("Rail Fence Cipher (Rails: " + to_string(rails) + ")", text, enc);
        }

        // ── CIPHER CHAIN ─────────────────────────────────
        else if (choice == 5) {
            CipherChain myChain;
            buildChain(myChain);
            string enc = myChain.encrypt(text);
            cout << "\n[CHAIN ENCRYPTED] : " << enc                 << endl;
            cout << "[CHAIN DECRYPTED] : " << myChain.decrypt(enc)  << endl;
            fileSys.saveHistory("Cipher Chain", text, enc);
        }

        // ── STEGANOGRAPHY ────────────────────────────────
        else if (choice == 6) {
            cout << "\n--- STEGANOGRAPHY MODE ---"                                         << endl;
            cout << "Step 1: Your message will be encrypted using a cipher."               << endl;
            cout << "Step 2: The encrypted text will be hidden inside a normal sentence."  << endl;

            cout << "\nSelect a cipher for encryption:"                                    << endl;
            cout << "  [1] Caesar   [2] Atbash   [3] Vigenere   [4] Rail Fence"           << endl;
            int stegChoice = getValidNumber("Choice: ");

            string encrypted = "";

            if (stegChoice == 1) {
                int k = getValidNumber("Enter Caesar Key (e.g., 3): ");
                CaesarCipher lock(k);
                encrypted = lock.encrypt(text);
            } else if (stegChoice == 2) {
                AtbashCipher lock;
                encrypted = lock.encrypt(text);
            } else if (stegChoice == 3) {
                string k = getValidKeyword("Enter Vigenere Keyword (alphabets only): ");
                VigenereCipher lock(k);
                encrypted = lock.encrypt(text);
            } else if (stegChoice == 4) {
                int r = getValidNumber("Enter number of Rails (e.g., 3): ");
                RailFenceCipher lock(r);
                encrypted = lock.encrypt(text);
            } else {
                cout << "[!] Invalid choice. Using Atbash by default." << endl;
                AtbashCipher lock;
                encrypted = lock.encrypt(text);
            }

            SteganoCipher stego;
            string hiddenSentence = stego.encrypt(encrypted);
            string recovered      = stego.decrypt(hiddenSentence);

            cout << "\n[ENCRYPTED TEXT]  : " << encrypted     << endl;
            cout << "[HIDDEN SENTENCE] : " << hiddenSentence  << endl;
            cout << "[RECOVERED]       : " << recovered       << endl;
            cout << "\n(Hint: First letter of each word = encrypted text!)" << endl;

            fileSys.saveHistory("Steganography Mode", text, hiddenSentence);
        }

        cout << "-----------------------------------------"  << endl;
        cout << "(Result saved to SecretHistory.txt)"         << endl;
    }

    return 0;
}
