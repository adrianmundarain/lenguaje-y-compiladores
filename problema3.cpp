#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <string>
#include <algorithm>
#include <regex>

using namespace std;

class CodeTranslator
{
private:
    vector<pair<string, string>> keywordsDictionary = {
        {"auto", "automatico"}, {"break", "romper"}, {"case", "caso"}, {"char", "caracter"}, {"const", "constante"}, {"continue", "continuar"}, {"default", "por_defecto"}, {"do", "hacer"}, {"double", "doble"}, {"else", "sino"}, {"enum", "enumeracion"}, {"extern", "externo"}, {"float", "decimal"}, {"for", "para"}, {"goto", "ir_a"}, {"if", "si"}, {"int", "entero"}, {"long", "largo"}, {"register", "registro"}, {"return", "retornar"}, {"short", "corto"}, {"signed", "con_signo"}, {"sizeof", "tamano_de"}, {"static", "estatico"}, {"struct", "estructura"}, {"switch", "seleccionar"}, {"typedef", "tipo_def"}, {"union", "union"}, {"unsigned", "sin_signo"}, {"void", "vacio"}, {"volatile", "volatil"}, {"while", "mientras"}};

    string inputFilename;
    string outputFilename;
    string fileContent;

public:
    CodeTranslator(const string &filename = "codigo.c")
        : inputFilename(filename), outputFilename("codigo_traducido.c") {}

    bool readFile()
    {
        ifstream file(inputFilename);
        if (!file.is_open())
        {
            cerr << "Error: No se pudo abrir el archivo: " << inputFilename << endl;
            return false;
        }

        fileContent = string((istreambuf_iterator<char>(file)),
                             istreambuf_iterator<char>());
        file.close();

        cout << "Archivo leido: " << inputFilename
             << " (" << fileContent.size() << " caracteres)" << endl;
        return true;
    }

    set<string> findKeywords()
    {
        set<string> foundKeywords;

        for (const auto &keywordPair : keywordsDictionary)
        {
            string pattern = "\\b" + keywordPair.first + "\\b";
            try
            {
                regex keywordRegex(pattern);
                if (regex_search(fileContent, keywordRegex))
                {
                    foundKeywords.insert(keywordPair.first);
                }
            }
            catch (const regex_error &e)
            {
                cerr << "Error en expresion regular para: " << keywordPair.first << endl;
            }
        }

        return foundKeywords;
    }

    void displayFoundKeywords(const set<string> &foundKeywords)
    {
        if (foundKeywords.empty())
        {
            cout << "No se encontraron palabras reservadas en " << inputFilename << endl;
            return;
        }

        cout << "Palabras reservadas encontradas y traducciones:" << endl;
        for (const auto &keyword : foundKeywords)
        {
            auto it = find_if(keywordsDictionary.begin(), keywordsDictionary.end(),
                              [&](const pair<string, string> &pair)
                              {
                                  return pair.first == keyword;
                              });
            if (it != keywordsDictionary.end())
            {
                cout << "  " << it->first << " -> " << it->second << endl;
            }
        }
    }

    string translateCode()
    {
        string translatedCode = fileContent;

        // Ordenar por longitud descendente para evitar reemplazos parciales
        sort(keywordsDictionary.begin(), keywordsDictionary.end(),
             [](const auto &a, const auto &b)
             {
                 return a.first.size() > b.first.size();
             });

        for (const auto &keywordPair : keywordsDictionary)
        {
            string pattern = "\\b" + keywordPair.first + "\\b";
            try
            {
                regex keywordRegex(pattern);
                translatedCode = regex_replace(translatedCode, keywordRegex, keywordPair.second);
            }
            catch (const exception &e)
            {
                cerr << "Error en reemplazo para: " << keywordPair.first << endl;
            }
        }

        return translatedCode;
    }

    bool writeTranslatedFile(const string &translatedContent)
    {
        ofstream outputFile(outputFilename);
        if (!outputFile.is_open())
        {
            cerr << "Error: No se pudo crear el archivo: " << outputFilename << endl;
            return false;
        }

        outputFile << translatedContent;
        outputFile.close();

        cout << "Se ha creado el archivo traducido: " << outputFilename << endl;
        return true;
    }

    void process()
    {
        if (!readFile())
        {
            return;
        }

        set<string> foundKeywords = findKeywords();
        displayFoundKeywords(foundKeywords);

        string translatedContent = translateCode();
        writeTranslatedFile(translatedContent);
    }

    void setInputFilename(const string &filename)
    {
        inputFilename = filename;
    }

    void setOutputFilename(const string &filename)
    {
        outputFilename = filename;
    }
};

void showUsage(const string &programName)
{
    cout << "Uso: " << programName << " [archivo_entrada]" << endl;
    cout << "  archivo_entrada: Archivo C a traducir (por defecto: codigo.c)" << endl;
}

int main(int argc, char **argv)
{
    string inputFile = "codigo.c";

    if (argc >= 2)
    {
        inputFile = argv[1];
    }

    if (argc > 2)
    {
        showUsage(argv[0]);
        return 1;
    }

    CodeTranslator translator(inputFile);
    translator.process();

    return 0;
}