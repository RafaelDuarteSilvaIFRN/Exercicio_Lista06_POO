#ifndef SERVICE_CLIENTE_HPP
#define SERVICE_CLIENTE_HPP

#include "../../models/Cliente/Cliente.hpp"
#include "../../models/ClienteDAO/ClienteDAO.hpp"

using namespace std;

class ServiceCliente{

    private:
        static ClienteDAO clienteDAO;

    public:
        static void cliente_admin();
        static void cliente_inserir(int id, const string& nome, const string& email, const string& fone, const string& senha, const string& funcao);
        static vector<Cliente> cliente_listar();
        static Cliente cliente_listar_id(int id);
        static Cliente cliente_login(const string& email, const string& senha);
        static int cliente_id();
        static void cliente_atualizar(int id, const string& nome, const string& email, const string& fone);
        static void cliente_excluir(int id);

};

#endif