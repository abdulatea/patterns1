#include <iostream>
#include <string>

using namespace std;

class Burger
{
private:
    string bun;
    int countBun = 0;
    string patty;
    int countPatty = 0;
    string cheese;
    int countCheese = 0;
    string veggies;
    int countVeggies = 0;
    string sauce;
    int countSauce = 0;
    string drink;
public:
    void setBun(const string& bun) { countBun++; this->bun = bun; }
    void setPatty(const string& patty) { countPatty++; this->patty = patty; }
    void setChees(const string& cheese) { countCheese++; this->cheese = cheese; }
    void setVeggies(const string& veggies) { countVeggies++; this->veggies = veggies; }
    void setSause(const string& sauce) { countSauce++; this->sauce = sauce; }
    void setDrink(const string& drink) { this->drink = drink; }

    void showOrder() const {
        cout << "Состав бургера: " << endl;
        cout << "\t- Булочка: x" << countBun << " " << bun << endl;
        cout << "\t- Котлета: x" << countPatty << " " << patty << endl;
        cout << "\t- Сыр: x" << countCheese << " " << cheese << endl;
        cout << "\t- Овощи: x" << countVeggies << " " << veggies << endl;
        cout << "\t- Соус: x" << countSauce << " " << sauce << endl;
        cout << "\t- Напиток: " << drink << endl;
    }
};

class BurgerBuilder {
protected:
    Burger* burger = nullptr;
public:
    virtual ~BurgerBuilder() {}
    void createBurger() { if (burger == nullptr) burger = new Burger(); }
    Burger* getBurger() { return burger; }

    virtual void buildBun() = 0;
    virtual void buildPatty() = 0;
    virtual void buildChees() = 0;
    virtual void buildVeggies() = 0;
    virtual void buildSause() = 0;
    virtual void buildDrink() = 0;
};

class ClassicBurger : public BurgerBuilder {
public:
    void buildBun() override { burger->setBun(" Классическая булка с кунжутом"); }
    void buildPatty() override { burger->setPatty(" Говяжья котлета"); }
    void buildChees() override { burger->setChees(" Чеддер"); }
    void buildVeggies() override { burger->setVeggies(" помидор, огурец"); }
    void buildSause() override { burger->setSause(" Кетчуп и майонез"); }
    void buildDrink() override { burger->setDrink("спрайт"); }
};

class VeganBurger : public BurgerBuilder {
public:
    void buildBun() override { burger->setBun(" Цельнозерновая булка"); }
    void buildPatty() override { burger->setPatty(" Котлета из сои"); }
    void buildChees() override { burger->setChees(" Веганский сыр"); }
    void buildVeggies() override { burger->setVeggies("Авокадо, шпинат, грибы"); }
    void buildSause() override { burger->setSause(" Веганский майонез и горчица"); }
    void buildDrink() override { burger->setDrink("вода"); }
};

class SpicyBurgerBuilder : public BurgerBuilder {
public:
    void buildBun() override { burger->setBun("острая булка с перцем"); }
    void buildPatty() override { burger->setPatty("куриная котлета с чили"); }
    void buildChees() override { burger->setChees("пеппер джек"); }
    void buildVeggies() override { burger->setVeggies("халапеньо, лук, салат"); }
    void buildSause() override { burger->setSause("острый соус"); }
    void buildDrink() override { burger->setDrink("острый лимонад"); }
};

class Cashier {
private:
    BurgerBuilder* builder;
public:
    void setBurger(BurgerBuilder* builder) { this->builder = builder; }

    Burger* assemble(bool extraVeggies = false)
    {
        builder->createBurger();
        builder->buildBun();
        builder->buildPatty();
        builder->buildChees();
        builder->buildVeggies();
        if (extraVeggies) {
            builder->buildVeggies();
        }
        builder->buildSause();
        builder->buildDrink();
        return builder->getBurger();
    }
};

int main()
{
    setlocale(0, "");
    Cashier cashier;

    ClassicBurger classicBurger;
    cashier.setBurger(&classicBurger);
    Burger* classic = cashier.assemble(true);
    cout << "classic burger extra vegies" << endl;
    classic->showOrder();
    cout << endl;

    VeganBurger veganBurger;
    cashier.setBurger(&veganBurger);
    Burger* vegan = cashier.assemble();
    cout << "vegan burger" << endl;
    vegan->showOrder();
    cout << endl;

    SpicyBurgerBuilder spicyBurger;
    cashier.setBurger(&spicyBurger);
    Burger* spicy = cashier.assemble();
    cout << "spicy burger" << endl;
    spicy->showOrder();

    delete classic;
    delete vegan;
    delete spicy;

    return 0;
}


//почему builder лучше:
//не нужно создавать много перегрузок конструктора для разных параметров
//легко кастомизировать
//читать легко
//гибкий, можно создавать много вариаций не меняя сам продукт
