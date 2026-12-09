#ifndef DAO_HPP
#define DAO_HPP

#include <vector>
#include <stdexcept>

using namespace std;

template <typename T>
class DAO {

protected:
    vector<T> objetos;

public:

    void Inserir(T obj) {
        Abrir();

        for (T elemento : objetos) {
            if (elemento.getId() == obj.getId()) {
                throw invalid_argument("Objeto ja cadastrado!");
            }
        }

        objetos.push_back(obj);
        Salvar();
    }

    vector<T> Listar() {
        Abrir();
        return objetos;
    }

    T Listar_Id(int id) {
        Abrir();

        for (T elemento : objetos) {
            if (elemento.getId() == id) {
                return elemento;
            }
        }

        throw invalid_argument("Objeto nao encontrado!");
    }

    void Atualizar(T obj) {
        Abrir();

        for (T& elemento : objetos) {
            if (elemento.getId() == obj.getId()) {
                elemento = obj;
                return;
            }
        }

        throw invalid_argument("Objeto nao encontrado!");
    }

    void Excluir(int id) {
        Abrir();

        for (int i = 0; i < objetos.size(); i++) {
            if (objetos[i].getId() == id) {
                objetos.erase(objetos.begin() + i);
                return;
            }
        }

        throw invalid_argument("Objeto nao encontrado!");
    }

    virtual void Abrir() = 0;
    virtual void Salvar() = 0;

    virtual ~DAO() = default;
};

#endif

