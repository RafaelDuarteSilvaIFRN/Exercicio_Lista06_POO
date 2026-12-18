#ifndef SERVICE_VENDA_HPP
#define SERVICE_VENDA_HPP

#include <vector>
#include "../../models/Venda/Venda.hpp"
#include "../../models/VendaDAO/VendaDAO.hpp"
#include "../../models/ClienteDAO/ClienteDAO.hpp"
#include "../ServiceVendaItem/serviceVendaItem.hpp"
#include "../ServiceProduto/serviceProduto.hpp"

using namespace std;

class ServiceVenda{

    private:
        static VendaDAO vendadao;
        static ClienteDAO clienteDAO;
    public:

        static void venda_inserir(int id, int id_cliente);
        static vector<Venda> venda_Listar();
        static Venda venda_listar_id(int id);
        static int venda_carrinho(int id_cliente);
        static int venda_CriarCarrinho(int id_cliente);
        static int venda_id();
        static void venda_atualizar(int id, int id_cliente, double total);
        static void venda_finalizar(int id_cliente);
        static void venda_excluir(int id);
        static void venda_distribuir(int idVenda, int idEntregador);
        static void venda_confirmarEntrega(int idVenda, int idEntregador);
};

#endif