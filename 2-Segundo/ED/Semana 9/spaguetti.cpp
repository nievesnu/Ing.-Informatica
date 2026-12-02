// EL código espagueti
// -------------------
// Estructuras de datos


// Utiliza las clases de la STL de C++ para este problema
// Añade los #include que creas necesarios

#include <iostream>
#include <cassert>
#include <map>
#include <sstream>


using namespace std;


// Implementa a continuación la función que trata un caso de prueba.
// Devuelve false si, en lugar de un caso de prueba, se encuentra 
// con el fin de fichero.

struct Instruction {
    string type;   // INCR o GOTO
    string var;    // nombre variable
    long long jump; // destino GOTO
};

bool tratar_caso() {
  // ...
  string line;

    while (true) {

        map<long long, Instruction> program;

        bool hayCaso = false;

        while (getline(cin, line)) {

            if (line == "BYE") {
                cout << "---\n";
                hayCaso = true;
                break;
            }

            hayCaso = true;

            stringstream ss(line);

            string first;
            ss >> first;

            // RUN
            if (first == "RUN") {

                int M;
                ss >> M;

                map<string, long long> vars;

                bool error = false;
                int executed = 0;

                auto pc = program.begin();

                while (pc != program.end() && executed < M) {

                    Instruction inst = pc->second;

                    // INCR
                    if (inst.type == "INCR") {

                        vars[inst.var]++;

                        ++pc;
                    }

                    // GOTO
                    else {

                        auto it = program.find(inst.jump);

                        if (it == program.end()) {
                            error = true;
                            break;
                        }

                        pc = it;
                    }

                    executed++;
                }

                if (error) {
                    cout << "ERROR\n";
                }
                else {

                    for (auto &[var, val] : vars) {
                        if (val != 0) {
                            cout << var
                                 << " = "
                                 << val
                                 << '\n';
                        }
                    }

                    cout << "OK\n";
                }
            }else {

                long long num = stoll(first);

                string op;
                ss >> op;

                Instruction inst;
                inst.type = op;

                if (op == "INCR") {
                    ss >> inst.var;
                }
                else { // GOTO
                    ss >> inst.jump;
                }

                // insertar o reemplazar
                program[num] = inst;
            }
        }

        if (!hayCaso) break;
    }
    return true;

}


int main() {  
  while (tratar_caso()) {  }

  return 0;
}