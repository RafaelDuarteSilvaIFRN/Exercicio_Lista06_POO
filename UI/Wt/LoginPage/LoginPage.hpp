#ifndef LOGIN_PAGE_HPP
#define LOGIN_PAGE_HPP

#include <Wt/WContainerWidget.h>
#include <functional>
#include <string>

class LoginPage : public Wt::WContainerWidget {

public:
    LoginPage(std::function<void(int, std::string)> aologar);

};

#endif