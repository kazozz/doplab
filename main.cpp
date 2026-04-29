#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

using namespace std;

string ubrspaces(string s) { //проверка пробелов
    string result = "";
    
    for (int i = 0; i < s.length(); i++) {
        char c = s[i];
        
        if (c == ' ') {
            if (i > 0 && s[i-1] != ' ' && result.length() > 0) {
                result = result + ' ';
            }
        } else {
            result = result + c;
        }
    }
    return result;
}

vector<string> split(string s) { //разбиение строки на слова
    vector<string> words;
    string word = "";
    
    for (int i = 0; i < s.length(); i++) {
        char c = s[i];
        
        if (c == ' ') {
            if (word != "") {
                words.push_back(word);
                word = "";
            }
        } else {
            word = word + c;
        }
    }
    if (word != "") {
        words.push_back(word);
    }
    return words;
}

string ubrcomma(string s) { //удаление запятых
    string result = "";
    
    for (int i = 0; i < s.length(); i++) {
        if (s[i] != ',') {
            result = result + s[i];
        }
    }
    return result;
}

int main() {
    
    //открываем файлы
    ifstream input("input.txt");
    ofstream output("output.txt");
    
    if (!input.is_open()) {
        cout << "Ошибка! Файл input.txt не открывается" << endl;
        return 1;
    }
    
    cout << "Файл успешно открыт!" << endl;
    
    int numpep; //колич. людей
    input >> numpep;
    
    vector<string> names(numpep); //имена людей
    for (int i = 0; i < numpep; i++) {
        input >> names[i];
    }
    
    map<string, double> potr; //сколько потратил
    map<string, double> dolzh; // сколько должен был потратить
    
    for (int i = 0; i < numpep; i++) {
        potr[names[i]] = 0.0;
        dolzh[names[i]] = 0.0;
    }
    
    string temp;
    getline(input, temp);
    
    double totalsum = 0.0;
    string line;
    
    while (getline(input, line)) {
        line = ubrspaces(line); //уборка пробелов
        if (line == "") continue;
        
        int slash = -1; //поиск слеша
        for (int i = 0; i < line.length(); i++) {
            if (line[i] == '/') {
                slash = i;
                break;
            }
        }
        //деление на части по слешу
        string peredslash;
        string posleslash;
        
        if (slash == -1) {
            peredslash = line;
            posleslash = "";
        } else {
            peredslash = line.substr(0, slash);
            posleslash = line.substr(slash + 2);
        }
        //кто сколько заплатит
        vector<string> pairs = split(peredslash);
        
        string zap = pairs[0];
        double amount = stod(pairs[1]);
        
        potr[zap] = potr[zap] + amount;
        totalsum = totalsum + amount;
        //кто не участвует
        vector<string> ex;
        
        if (posleslash != "") {
            vector<string> rex = split(posleslash);
            for (int i = 0; i < rex.size(); i++) {
                string ubrname = ubrcomma(rex[i]);
                ex.push_back(ubrname);
            }
        }
        //доля каждого
        int inv = int(numpep - ex.size());
        double share = amount / inv;
        //чел исключен?
        for (int i = 0; i < numpep; i++) {
            bool isExcl = false;
            for (int j = 0; j < ex.size(); j++) {
                if (names[i] == ex[j]) {
                    isExcl = true;
                    break;
                }
            }
            if (!isExcl) {
                dolzh[names[i]] = dolzh[names[i]] + share;
            }
        }
    }
    //вывод кто сколько потратил и сколько должен был потратить
    for (int i = 0; i < numpep; i++) {
        output << names[i] << " " << potr[names[i]] << " " << dolzh[names[i]] << endl;
    }
    //баланс
    map<string, double> balance;
    for (int i = 0; i < numpep; i++) {
        balance[names[i]] = dolzh[names[i]] - potr[names[i]];
    }
    //кто должен и кому должны
    vector<string> dolg;
    vector<double> sumdolg;
    vector<string> poluch;
    vector<double> sumpoluch;
    
    for (int i = 0; i < numpep; i++) {
        string name = names[i];
        double bal = balance[name];
        
        if (bal > 0.001) {
            dolg.push_back(name);
            sumdolg.push_back(bal);
        } else if (bal < -0.001) {
            poluch.push_back(name);
            sumpoluch.push_back(-bal);
        }
    }
    int d = 0; //индекс должника
    int p = 0; //индекс получателя
    
    while (d < dolg.size() && p < poluch.size()) {
        double trans; //сумма перевода
        if (sumdolg[d] < sumpoluch[p]) {
            trans = sumdolg[d];
        } else {
            trans = sumpoluch[p];
        }
        
        output << dolg[d] << " " << trans << " " << poluch[p] << endl;
        
        sumdolg[d] = sumdolg[d] - trans;
        sumpoluch[p] = sumpoluch[p] - trans;
        
        if (sumdolg[d] < 0.001) d++;
        if (sumpoluch[p] < 0.001) p++;
    }
    input.close();
    output.close();
    
    cout << "Готово! Результат в файле output.txt" << endl;
    
    return 0;
}
