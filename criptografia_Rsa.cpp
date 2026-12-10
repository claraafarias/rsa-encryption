#include <math.h>
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;
#define int long long

int prime(int n)
{
    if (n == 2)
        return 1;
    if (n % 2 == 0)
        return 0;
    int i;
    for (i = 3; i <= sqrt(n); i+=2)
    {
        if (n%i == 0)
            return 0;
    }
    return 1;
}

int mdc_euclides(int a, int b)
{
    if (b == 0)
        return a;
    
    return mdc_euclides(b, a % b);
}

int powmod(int base, int exp, int mod)
{
    int result = 1;
    base %= mod;
    while (exp > 0)
    {
        if (exp % 2 == 1) result = result * base % mod;
        base = base * base % mod;
        exp /= 2;
    }
    return result;
}

int euclides_quotients(int a, int b, vector<int> &quotients)
{
    if (b == 0)
    {
        return a;
    }

    quotients.push_back(a/b);

    return euclides_quotients(b, a % b, quotients);
}

void operar_vetor(int i, int n, vector<int> &quotients)
{
    if (i == n)
        return;
    
    quotients[i] = quotients[i] * quotients[i-1] + quotients[i-2];
    
    operar_vetor(i+1, n, quotients);
}

int find_coefficient(vector<int> &quotients, int e, int phi)
{
    quotients.pop_back();

    reverse(quotients.begin(), quotients.end());


    quotients.insert(quotients.begin(), 1);
    quotients.insert(quotients.begin(), 0);

    operar_vetor(2, quotients.size(), quotients);

    if (quotients.size() % 2 == 0) quotients[quotients.size()-2] *= -1;
    else quotients[quotients.size()-1] *= -1;
    
    int s = quotients[quotients.size()-2];
    int t = quotients[quotients.size()-1];
    if (e < phi)
    {
        return t;
    }
    return s;
}

int public_key(char type, int p, int q)
{
    int key;
    if (type=='e')
    {
        while (true)
        {
            cout << "Enter " << type << " (restriction: must be coprime with (p-1)(q-1) ):" << endl;
            cin >> key;
            if (mdc_euclides(key, (p-1)*(q-1))==1)
            {
                cout << endl << "YOUR KEYS HAVE BEEN ACCEPTED" <<endl;
                return key;
            }
        }        
    }
    else 
    { 
        while (true)
        {
            cout << "Enter " << type << " (restriction: must be prime, greater than 1 and different from 'p' and 'q'):" << endl;
            cin >> key;
            if (prime(key) && key > 1 && key != p)
                return key;
        } 
    }
    return 0;
}

void encrypt(vector<int> &encrypted_message)
{
    vector<int> transcribed_message; 

    cout << "Enter your message to be encrypted:" << endl;

    string message;
    cin.ignore();
    getline(cin, message);

    for (int i = 0; i < message.length(); i++)
    {
        char letter = tolower(message[i]);
        int ascii = letter;
        if (letter == ' ')
        {
            ascii = 28;
        }
        else ascii-= 95; 
        transcribed_message.push_back(ascii); 
    }

    int n; int e;
    cout << "Enter your N:\n";
    cin >> n;

    cout << "Enter your E:\n";
    cin >> e;

    for (int i = 0; i < transcribed_message.size(); i++) 
    {
        int m = transcribed_message[i];
        int c; 
        c = powmod(m, e, n);
        encrypted_message.push_back(c);  
    }
}

int find_modular_inverse(int phi, int e)
{
    vector<int> quotients;

    euclides_quotients(phi, e, quotients);

    int modular_inverse = find_coefficient(quotients, e, phi);
    
    if (modular_inverse < 0) modular_inverse += phi;
    if (modular_inverse >= phi) modular_inverse %= phi;
    return modular_inverse; 
}

signed main()
{
    while (true)
    {
        int p = 1, q = 1, e = -1, n = -1;
        cout << endl << "CHOOSE AN OPTION: \n[1] GENERATE PUBLIC KEY\n[2] ENCRYPT\n[3] DECRYPT\n[4] QUIT\n";

        int option; 

        cin >> option; 
        if (option == 4)
        {
            break;
        }

        if (option==1)
        {
            while (p*q <= 28)
            {
                p = public_key('p', p, q);
                q = public_key('q', p, q);
                if (p*q <= 28)
                {
                    cout << "p*q must be greater than 28.\n";
                }
            }
            e = public_key('e', p, q);
            n = p*q;
            printf("YOUR KEYS ARE:\nn: %lld\ne: %lld\n", n, e);

            ofstream archive_out ("public_keys.txt");

            archive_out << "N: " << n << endl << "E: " << e << endl;

            archive_out.close();
        }
        if (option == 2)
        {   
            vector<int> encrypt_message;
            encrypt(encrypt_message);
            cout << "YOUR ENCRYPTED MESSAGE IS: " << endl;
            ofstream archive_out ("encrypted_message.txt");

            for (int i = 0; i < encrypt_message.size(); i++)
            { 
                cout << encrypt_message[i] << ' ';
                archive_out << encrypt_message[i] << ' ';
            }
            
            archive_out.close();

            cout << endl;
        }
        if (option == 3)
        {
            int p, q, e;
            cout << "Enter your P, Q and E:" << endl;
            cin >> p >> q >> e;
            cout << "Enter your encrypted message below: " << endl;
            cin.ignore();
            string encrypted_message;
            getline(cin, encrypted_message);

            stringstream ss(encrypted_message);
            int encrypted_character;
            string decrypted_message; 
            char decrypted_character;
            
            int phi = (p-1)*(q-1);
            int d = find_modular_inverse(phi, e);
            int n = p*q;

            while (ss >> encrypted_character)
            {
                int decrypted_character_value = powmod(encrypted_character, d, n);
                if (decrypted_character_value!=28)
                {
                    decrypted_character = decrypted_character_value + 95;
                }
                else 
                {
                    decrypted_character = ' ';
                }
                decrypted_message+=decrypted_character; 
            }
            cout << "YOUR MESSAGE HAS BEEN DECRYPTED SUCCESSFULLY!" << endl << "YOUR SENTENCE IS: " << decrypted_message << endl;
            
            ofstream archive_out ("decrypted_message.txt");

            archive_out << decrypted_message << endl;

            archive_out.close();
        }
    }
    return 0;
}