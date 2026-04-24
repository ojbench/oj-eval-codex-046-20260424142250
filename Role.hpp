#include <string>
#include <iostream>
#ifndef ROLE_HPP
#define ROLE_HPP
namespace final{

    class Fighter;
    class Protector;
    class Caster;

    class Base{
        friend class Fighter;
        friend class Protector;
        friend class Caster;
    private:
        // WARNING: NO OTHER MEMBER VARIABLE IS ALLOWED TO BE ADDED HERE.
        std::string name;
        int health, attack;
        bool alive, defensive;
        inline static int aliveNumber = 0; // current total alive roles
    public:
        // WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        // WARNING: THIS CLASS(Base) CAN NOT BE INSTANTIATED.
        // WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION

        static int getAliveNumber(){
            return aliveNumber;
        }

        virtual ~Base() = default;

        // Make Base abstract; only derived classes may construct via this
    protected:
        Base(const std::string& n, const int h, const int a)
            : name(n), health(h), attack(a), alive(true), defensive(false)
        {
            ++aliveNumber;
        }

    public:
        virtual void launch_attack(Base* target) = 0;
        virtual void defend(bool flag) = 0;

        bool isAlive(){
            return alive;
        }

        bool isDefensive(){
            return defensive;
        }
    };

    class Fighter:public Base{
    public:
        // WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        // WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Fighter (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = 1;
                health += 3;
                attack += 2;
            } else {
                defensive = 0;
            }
        }
    };

    class Protector:public Base{
    public:
        // WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        // WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Protector (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = 1;
                health += 7;
                attack += 1;
            } else {
                defensive = 0;
            }
        }
    };

    class Caster:public Base{
    public:
        // WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        // WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Caster (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = 1;
                health += 5;
            } else {
                defensive = 0;
            }
        }
    };

    // Helper for role name output based on dynamic type
    inline const char* role_name(Base* p){
        if (dynamic_cast<Fighter*>(p)) return "Fighter";
        if (dynamic_cast<Protector*>(p)) return "Protector";
        return "Caster";
    }

    inline void Fighter::launch_attack(Base *target) {
        int coeff = (dynamic_cast<Caster*>(target) != nullptr) ? 2 : 1;
        int raw_damage = attack * coeff;
        if (!target->defensive){
            target->health -= raw_damage;
        } else {
            int dmg = raw_damage - target->attack;
            if (dmg < 0) dmg = 0;
            target->health -= dmg;
            // recoil for non-Caster attacker (Fighter suffers recoil)
            this->health -= target->attack;
        }

        // Handle deaths; target first if both die
        if (target->alive && target->health <= 0){
            target->alive = false;
            --Base::aliveNumber;
            std::cout << role_name(target) << ' ' << target->name << " is killed\n";
        }
        if (this->alive && this->health <= 0){
            this->alive = false;
            --Base::aliveNumber;
            std::cout << "Fighter " << this->name << " is killed\n";
        }
    }

    inline void Protector::launch_attack(Base *target) {
        int coeff = (dynamic_cast<Fighter*>(target) != nullptr) ? 2 : 1;
        int raw_damage = attack * coeff;
        if (!target->defensive){
            target->health -= raw_damage;
        } else {
            int dmg = raw_damage - target->attack;
            if (dmg < 0) dmg = 0;
            target->health -= dmg;
            // recoil for non-Caster attacker (Protector suffers recoil)
            this->health -= target->attack;
        }

        if (target->alive && target->health <= 0){
            target->alive = false;
            --Base::aliveNumber;
            std::cout << role_name(target) << ' ' << target->name << " is killed\n";
        }
        if (this->alive && this->health <= 0){
            this->alive = false;
            --Base::aliveNumber;
            std::cout << "Protector " << this->name << " is killed\n";
        }
    }

    inline void Caster::launch_attack(Base *target) {
        int coeff = (dynamic_cast<Protector*>(target) != nullptr) ? 2 : 1;
        int raw_damage = attack * coeff;
        if (!target->defensive){
            target->health -= raw_damage;
        } else {
            int dmg = raw_damage - target->attack;
            if (dmg < 0) dmg = 0;
            target->health -= dmg;
            // Caster takes no recoil
        }

        if (target->alive && target->health <= 0){
            target->alive = false;
            --Base::aliveNumber;
            std::cout << role_name(target) << ' ' << target->name << " is killed\n";
        }
        if (this->alive && this->health <= 0){
            this->alive = false;
            --Base::aliveNumber;
            std::cout << "Caster " << this->name << " is killed\n";
        }
    }
}
#endif // ROLE_HPP

