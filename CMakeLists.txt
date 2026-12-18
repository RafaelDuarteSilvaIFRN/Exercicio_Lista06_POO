
cmake_minimum_required(VERSION 3.16)

project(ComercioWeb LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Wt REQUIRED)
find_package(nlohmann_json REQUIRED)

file(GLOB_RECURSE MODEL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/models/*.cpp"
)

file(GLOB_RECURSE SERVICE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/service/*.cpp"
)


add_executable(ComercioWeb
    main_wt.cpp
    UI/Wt/ClientePage/ClientePage.cpp
    UI/Wt/ProdutoPage/ProdutoPage.cpp
    UI/Wt/ClienteProdutoPage/ClienteProdutoPage.cpp
    UI/Wt/CategoriaPage/CategoriaPage.cpp
    UI/Wt/VendaPage/VendaPage.cpp
    UI/Wt/VendaItemPage/VendaItemPage.cpp
    UI/Wt/CadastroPage/CadastroPage.cpp
    UI/Wt/LoginPage/LoginPage.cpp 
    UI/Wt/MinhasComprasPage/MinhasComprasPage.cpp 
    UI/Wt/CarrinhoPage/CarrinhoPage.cpp
    UI/Wt/EntregadorPage/EntregadorPage.cpp
    ${MODEL_SOURCES}
    ${SERVICE_SOURCES}
)


target_link_libraries(ComercioWeb PRIVATE
    Wt::Wt
    Wt::HTTP
    nlohmann_json::nlohmann_json
)
