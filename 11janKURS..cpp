#include <iostream>
#include <vector>
#include <stack>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <locale>
#include <limits>
#include <sstream>

using namespace std;

/* ---------- Безопасный ввод ---------- */
int readInt(const string& msg, int minVal, int maxVal) {
    int x;
    while (true) {
        cout << msg;
        cin >> x;

        if (cin.fail() || x < minVal || x > maxVal) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода. Повторите попытку.\n";
        }
        else {
            return x;
        }
    }
}

/* ---------- Вспомогательная функция: найти свободное имя файла ---------- */
string getNextAvailableFilename(const string& baseName) {
    int index = 0;
    string name;
    while (true) {
        if (index == 0)
            name = baseName + ".txt";
        else {
            stringstream ss;
            ss << baseName << index << ".txt";
            name = ss.str();
        }
        ifstream fin(name);
        if (!fin.is_open()) break;
        index++;
    }
    return name;
}

/* ---------- Класс Graph ---------- */
class Graph {
private:
    int n;
    bool directed;
    vector<vector<int>> adj;
    vector<int> inDeg, outDeg;

public:
    Graph(int vertices = 0, bool dir = false)
        : n(vertices), directed(dir) {
        adj.assign(n, {});
        inDeg.assign(n, 0);
        outDeg.assign(n, 0);
    }

    bool isEmpty() const { return n == 0; }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        outDeg[u]++;
        inDeg[v]++;
        if (!directed) {
            adj[v].push_back(u);
            outDeg[v]++;
            inDeg[u]++;
        }
    }

    vector<vector<int>> getAdjMatrix() const {
        vector<vector<int>> matrix(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++)
            for (int v : adj[i])
                matrix[i][v]++;
        return matrix;
    }

    void showAdjMatrix() const {
        if (isEmpty()) {
            cout << "Граф не задан.\n";
            return;
        }
        auto m = getAdjMatrix();
        cout << "\nМатрица смежности:\n   ";
        for (int i = 0; i < n; i++) cout << i << " ";
        cout << "\n";
        for (int i = 0; i < n; i++) {
            cout << i << ": ";
            for (int j = 0; j < n; j++) cout << m[i][j] << " ";
            cout << "\n";
        }
    }

    bool checkEuler() const {
        if (directed) {
            for (int i = 0; i < n; i++)
                if (inDeg[i] != outDeg[i])
                    return false;
        }
        else {
            for (int i = 0; i < n; i++)
                if (adj[i].size() % 2 != 0)
                    return false;
        }
        return true;
    }

    vector<int> findEulerCycle() const {
        vector<int> path;
        if (isEmpty() || !checkEuler()) return path;

        vector<vector<int>> tempAdj = adj;
        stack<int> st;
        st.push(0);

        while (!st.empty()) {
            int v = st.top();
            if (!tempAdj[v].empty()) {
                int u = tempAdj[v].back();
                tempAdj[v].pop_back();
                if (!directed) {
                    for (auto it = tempAdj[u].begin(); it != tempAdj[u].end(); ++it) {
                        if (*it == v) { tempAdj[u].erase(it); break; }
                    }
                }
                st.push(u);
            }
            else {
                path.push_back(v);
                st.pop();
            }
        }
        return path;
    }

    void saveToFile(const string& name) const {
        ofstream fout(name);
        auto m = getAdjMatrix();
        fout << n << "\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) fout << m[i][j] << " ";
            fout << "\n";
        }
        fout.close();
    }

    void saveEulerCycle(const vector<int>& cycle, const string& name) const {
        if (cycle.empty()) {
            cout << "Эйлеров цикл пуст, нечего сохранять.\n";
            return;
        }
        ofstream fout(name);
        for (int v : cycle) fout << v << " ";
        fout.close();
        cout << "Эйлеров цикл сохранён в файл " << name << "\n";
    }

    static Graph loadFromFile(const string& name) {
        ifstream fin(name);
        if (!fin) {
            cout << "Ошибка открытия файла.\n";
            return Graph();
        }
        int n; fin >> n;
        Graph g(n, false);
        for (int i = 0; i < n; i++)
            for (int j = 0, x; j < n; j++) {
                fin >> x;
                while (x--) g.addEdge(i, j);
            }
        fin.close();
        return g;
    }

    static Graph generateRandom(int n, int m, bool dir) {
        Graph g(n, dir);
        srand(time(nullptr));
        for (int i = 0; i < m; i++)
            g.addEdge(rand() % n, rand() % n);
        return g;
    }

    static Graph generateEulerGraph(int n, bool dir) {
        Graph g(n, dir);
        if (!dir) {
            for (int i = 0; i < n; i++) g.addEdge(i, (i + 1) % n);
        }
        else {
            for (int i = 0; i < n; i++) g.addEdge(i, (i + 1) % n);
        }
        return g;
    }
};

/* ---------- Интерфейс ---------- */
void welcomeScreen() {
    cout << "=============================================\n";
    cout << " Курсовая работа\n";
    cout << " Тема: 16. Реализация алгоритма нахождения Эйлеровых циклов \n";
    cout << " Студент: Кодиров А.Н.\n";
    cout << " Группа: 24ВВВ1\n";
    cout << "=============================================\n";
    cout << "Нажмите Enter для продолжения...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showMenu() {
    cout << "\n--- Главное меню ---\n";
    cout << "1. Ручной ввод графа\n";
    cout << "2. Загрузка графа из файла\n";
    cout << "3. Случайная генерация графа\n";
    cout << "4. Генерация Эйлерова графа\n";
    cout << "5. Показать матрицу смежности\n";
    cout << "6. Найти эйлеров цикл\n";
    cout << "0. Выход\n";
}

/* ---------- main ---------- */
int main() {
    setlocale(LC_ALL, "Russian");
    welcomeScreen();

    Graph graph;
    vector<int> lastCycle;

    while (true) {
        showMenu();
        int choice = readInt("Выбор: ", 0, 6);

        if (choice == 0) break;

        if (choice == 1) {
            int n = readInt("Количество вершин: ", 1, 100);
            int m = readInt("Количество рёбер: ", 0, 1000);
            int dir = readInt("Ориентированный (1) / Неориентированный (0): ", 0, 1);

            graph = Graph(n, dir);
            for (int i = 0; i < m; i++) {
                int u = readInt("Откуда: ", 0, n - 1);
                int v = readInt("Куда: ", 0, n - 1);
                graph.addEdge(u, v);
            }

            string fname = getNextAvailableFilename("matrix");
            graph.saveToFile(fname);
            cout << "Матрица автоматически сохранена в файл " << fname << "\n";
        }
        else if (choice == 2) {
            string name;
            cout << "Имя файла: ";
            cin >> name;
            graph = Graph::loadFromFile(name);
        }
        else if (choice == 3) {
            int n = readInt("Вершины: ", 1, 100);
            int m = readInt("Рёбра: ", 0, 1000);
            int dir = readInt("Ориентированный (1) / Неориентированный (0): ", 0, 1);
            graph = Graph::generateRandom(n, m, dir);

            string fname = getNextAvailableFilename("matrix");
            graph.saveToFile(fname);
            cout << "Матрица автоматически сохранена в файл " << fname << "\n";
        }
        else if (choice == 4) {
            int n = readInt("Количество вершин для эйлерова графа: ", 1, 100);
            int dir = readInt("Ориентированный (1) / Неориентированный (0): ", 0, 1);
            graph = Graph::generateEulerGraph(n, dir == 1);

            string fname = getNextAvailableFilename("matrix");
            graph.saveToFile(fname);
            cout << "Эйлеров граф сгенерирован и сохранён в файл " << fname << "\n";
        }
        else if (choice == 5) {
            graph.showAdjMatrix();
        }
        else if (choice == 6) {
            lastCycle = graph.findEulerCycle();
            if (lastCycle.empty())
                cout << "Эйлеров цикл не существует.\n";
            else {
                cout << "Эйлеров цикл: ";
                for (int v : lastCycle) cout << v << " ";
                cout << "\n";

                string fname = getNextAvailableFilename("result");
                graph.saveEulerCycle(lastCycle, fname);
            }
        }
    }

    cout << "Программа завершена.\n";
    return 0;
}
