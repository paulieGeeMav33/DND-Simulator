//Assignment header files
#include "Character.hpp"
#include "Monster.hpp"
#include "Damage.hpp"
#include "Item.hpp"
#include "Player.hpp"
#include "utils.hpp"
#include "Weapon.hpp"
#include <string.h>
#include <iostream>
#include <fstream>
#include <map>
#include <unordered_map>


using namespace std;

void print_menu(){
    cout << "0:Print Map\n1:Add Monsters\n2:Load CSV\n3:Monster combat\n4:Quit\n>";
}
void print_map(vector<Monster> map1){
    for(Monster m : map1){
        cout << m;
    }
}
/*- Name
- Type
- HP
- AC
- STR
- DEX
- CON
NAME,LEVEL,HP,AC,SPEED,STR,DEX,CON,INT,WIS,CHA,HITBONUS,DMG*/

Monster make_monster(){
    string name = "";
    int cr = 0;
    int xp = 0;
    cout << "Eneter the name:";
    cin >> name;
    cout << "Enter the cr:";
    cin >> cr;
    cout << "Enter the xp:";
    cin >> xp;
    Monster m = {name,cr,xp};
    cout << "Enter the level";
    cin >> m.level();
    cout << "Enter the HP:";
    cin >> m.hp();
    cout << "Enter the AC:";
    cin >> m.ac();
    cout << "Enter the STR:";
    cin >> m.strength();
    cout << "Enter the DEX:";
    cin >> m.dexterity();
    cout << "Enter the CON:";
    cin >> m.constitution();
    cout << "Enter the INT:";
    cin >> m.intelligence();
    cout << "Enter the WIS:";
    cin >> m.wisdom();
    cout << "Enter the CHA:";
    cin >> m.charisma();

    //Weapon characteristics
    string weaponName = "" , damageRoll = "";
    int bonus = 0;

    cout << "Enter weapon name:";
    cin >> weaponName;
    cout << "Enter Weapon hit bonus:";
    cin >> bonus;
    cout << "Enter damage roll:";
    cin >> damageRoll;
    Weapon wp = Weapon(weaponName,bonus,Damage(damageRoll));
    m.weapon() = wp;

    // int damage = 0, hitBounus = 0;
    // cout << "Enter the weapon damage:";
    // cin >> damage;
    // cout << "Enter the weapon hitBonus:";
    // cin >> hitBounus;
    // m.weapon() = Weapon("Bite",hitBounus,Damage(damage));


    return m;

}

//Prints map
void print_map(unordered_map<string,Monster> m){
    for(const pair p:m){
        cout <<p.second;
    }
}

int main(){
    int input = 0;
    unordered_map <string,Monster> hashMap = {};
    
    while(input != 4){
        print_menu();
        cin >> input;
        switch(input){
            case (0):
            {
                print_map(hashMap);
                break;
            }
            case (1):
            {
                Monster mon = make_monster();
                if(hashMap.count(mon.name()) == 0){
                    hashMap.emplace(mon.name(),mon);
                }
                else{
                    cout << "Monster already in map.";
                }
                break;
            }
            case(2):
            {
                string fileName = "";
                cout << "Enter the csv file name:";
                cin >> fileName;
                string csvLine;
                ifstream file(fileName);
                if(file.is_open()){
                    getline(file,csvLine);
                    while(getline(file,csvLine)){
                        Monster mon;
                        mon.loadFromCSV(csvLine);
                        if(hashMap.count(mon.name()) == 0){
                            hashMap.emplace(mon.name(),mon);
                        }
                        else{
                            cout << "Monster already in map.";
                        }
                            }
                }
                else{
                    cout << "Incorrect file input please try again\n";
                    break;
                }
                break;
            }
            case(3):
            {
                if(hashMap.size() < 2){
                    cout << "Need at least two monsters to battle. Please add more.\n";
                    break;
                }
                string mon1 = "", mon2 = "";
                cout << "Enter the first monsters name:";
                cin >> mon1;
                cout << "Enter the second monsters name:";
                cin >> mon2;
                while(hashMap.count(mon1) == 0 || hashMap.count(mon2) == 0){
                    cout << "One or both of your monsters is not in the map. Please add them and try again." << endl;
                    cout << "Enter the first monsters name:";
                    cin >> mon1;
                    cout << "Enter the second monsters name:";
                    cin >> mon2;
                }
                Monster m1 = hashMap[mon1];
                Monster m2 = hashMap[mon2];
                int hp1 = m1.hp();
                int hp2 = m2.hp();

                while (m1.hp() > 0 && m2.hp() > 0)
                {
                    m1.attack(m2);
                    m2.attack(m1);
                }
                m1.hp() = hp1;
                m2.hp() = hp2;
                

                break;
            }
            case(4):
            cout << "Good bye!\n";
                break;
            default:
            cout << "Invalid input please try again\n";
                break;
        }
    }
    hashMap.clear();
    return 0;
}