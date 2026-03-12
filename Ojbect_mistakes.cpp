#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cassert>
using namespace std;

class NPC 
{
    protected:
    static int nextid;
    static int activeCount;
    int id;
    vector<string> personalInventory;

    static inline const string moods[] = {"Depressed", "Bad", "Indifferent", "Normal", "Good", "Happy"};
    static inline const string weather[] = {"Sunny", "Cloudy", "Overcast", "Rainy", "Snowy", "Stormy", "Foggy", "Windy"};
    static const int max_inventory_size = 5;
    string favweather;
    string name;
    string currentMood;
    double a;
    double cash;
    double thirst = 0;
    double hunger = 0;
    
    public:
    // Constructors
    NPC(string name, double a, double cash, vector<string> personalInventory, string favweather, string currentMood, double thirst, double hunger) {
    setname(name);
    seta(a);
    setcash(cash);
    setthirst(thirst);
    sethunger(hunger);
    setfavweather(favweather);
    setcurrentMood(currentMood);
    setpersonalInventory(personalInventory);

    this->id = ++nextid;
    activeCount++;
    }

    NPC(string name, double a, double cash) {
        setname(name);
        seta(a);
        setcash(cash);

        this->id = ++nextid;
        activeCount++;
    }
    ~NPC() {
    activeCount--;
    }

    //Getters
    int getid() const { 
        return id; 
    }
    string getname() const { 
        return name; 
    }
    double geta() const { 
        return a; 
    }
    double getcash() const { 
        return cash; 
    }
    double getthirst() const { 
        return thirst; 
    }
    double gethunger() const { 
        return hunger; 
    }
    string getfavweather() const { 
        return favweather; 
    }
    string getcurrentMood() const { 
        return currentMood; 
    }
    vector<string> getpersonalInventory() const { 
        return personalInventory; 
    }
    static int getactiveCount() { 
        return activeCount; 
    }

//setters
    void setname(string name) {
        if (islower(name[0])) {
            name[0] = (char)toupper(name[0]);
        }

        this->name = name;
    }

    void setcash(double cash) {
        if (cash >= 0) {
            this->cash = cash;
        }
        else {
            throw invalid_argument("Money can't be lower than 0!");
        }

        this->cash = cash;
    } 
    void seta(double a) {
        if (a >= 0 && a <= 100) {
            this->a = a;
        }
        else {
            throw invalid_argument("a might be only inbetween 0 and 100");
        }
    }
    void setthirst(double thirst) {
        if (thirst >= 0 && thirst <= 100) {
            this->thirst = thirst;
        }
        else{
            throw invalid_argument("thirst might be only inbetween 0 and 100");
        }

    }
    void sethunger(double hunger) {
        if (hunger >= 0 && hunger <= 100) {
            this->hunger = hunger;    
        }
        else {
            throw invalid_argument("hunger might be only inbetween 0 and 100");
        }
    }
    void setcurrentMood(string currentMood) {
        bool found = false;
        for (const string& mood : moods) {
            if (currentMood == mood) {
                found = true;
                break;
            }
        }
        if (!found) {
            throw invalid_argument("This mood does not exist!");
        }

        this->currentMood = currentMood;
    }
    void setfavweather(string favweather) {
        bool found = false;
        for (const string& w : weather) {
            if (favweather == w) {
                found = true;
                break;
            }
        }
        if (!found) {
            throw invalid_argument("Invalid weather type!");
        }
        this->favweather = favweather;
    }
    void setpersonalInventory(vector<string> personalInventory) {
        this->personalInventory = personalInventory;
        }

    // Get information about created NPC
    string toString() const {
        stringstream info;
        if (currentMood.empty()){
            info << id << ";"
                << name << ";"
                << a << ";" 
                << cash << ";";
        }
        else {
            info << id << ";"
                << name << ";"
                << a << ";" 
                << cash << ";"
                << currentMood << ";"
                << favweather << ";"
                << thirst << ";"
                << hunger << ";";
        }
        return info.str();
    }
};

// Initialization.
int NPC::nextid = 0;
int NPC::activeCount = 0;

int main() 
{
    try
    {
        assert(NPC::getactiveCount() == 0);
        { //Classo pradžia, po kurio uždarymo aktyvuojamas destruktorius

        NPC Rien("Rien", 35, 1000000, {"Hatchet", "Stiletto", "Sword", "Rapier", "Hammer", "Great Sword", "Lance", "Whip", "Scythe"}, "Rainy", "Depressed", 100, 100);
        NPC Roland("Roland", 30, 1);

        // Assertion check.
        assert(Rien.getid() == 1);
        assert(Rien.getname() == "Rien");
        assert(Rien.geta() == 35);
        assert(Rien.getcash() == 1000000);
        assert(Rien.getthirst() == 100);
        assert(Rien.gethunger() == 100);
        assert(Rien.getfavweather() == "Rainy");
        assert(Rien.getcurrentMood() == "Depressed");
        assert(Rien.getpersonalInventory().size() < 10);

        cout << Rien.toString() << endl;
        cout << Roland.toString() << endl;
        // 

        // New and delete method.
        NPC* YieSang = new NPC("Yie Sang", 23, 100);
        if (YieSang != nullptr) {
            cout << YieSang->toString() << endl;
        }
        
        delete YieSang;

        assert(NPC::getactiveCount() == 2);
        cout << "Your current NPC count after deleting the last one: " << NPC::getactiveCount() << "\n" << "\n";
        //

        // Updated info about one of the objects.
        assert(Roland.getname() == "Roland");
        Roland.setname("Black Silence Roland");
        assert(Roland.getname() == "Black Silence Roland");
        assert(Roland.geta() == 30);
        Roland.seta(45);
        assert(Roland.geta() == 45);
        assert(Roland.getcash() == 1);
        Roland.setcash(0);
        assert(Roland.getcash() == 0);
        assert(Roland.getthirst() == 0);
        Roland.setthirst(100);
        assert(Roland.getthirst() == 100);
        assert(Roland.gethunger() == 0);
        Roland.sethunger(100);
        assert(Roland.gethunger() == 100);
        assert(Roland.getcurrentMood() == ""); 
        Roland.setcurrentMood("Depressed");
        assert(Roland.getcurrentMood() == "Depressed");
        assert(Roland.getfavweather() == "");
        Roland.setfavweather("Cloudy");
        assert(Roland.getfavweather() == "Cloudy");
        assert(Roland.getpersonalInventory().empty());
        Roland.setpersonalInventory({"Allas Workshop", "Wheels Industry", "Zelkova Workshop", "Old Boys Workshop", "Mook Workshop", "Ranga Workshop", "Crystal Atelier", "Atelier Logic", "Durandal", "Furioso"});
        assert(Roland.getpersonalInventory().size() == 10);
    

        cout << "Updated Roland: " << Roland.toString() << endl;
        cout << "Active count still: " << NPC::getactiveCount() << endl << endl;
        //

        // Create a list of objects for the class
        vector<NPC*>* BSxHFxAngela = new vector<NPC*>();

        BSxHFxAngela->push_back(new NPC("Don Quixote", 29, 100));
        BSxHFxAngela->push_back(new NPC("Faust", 25, 10000));
        BSxHFxAngela->push_back(new NPC("Heatclif", 21, 502));
            
        for (int i = 0; i < 3; i++) {
            cout << (*BSxHFxAngela)[i]->toString() << endl;
        }

        cout << endl;
        cout << "Count with dynamic list: " << NPC::getactiveCount() << endl << endl;

        delete (*BSxHFxAngela)[0]; 
        delete (*BSxHFxAngela)[1];
        delete (*BSxHFxAngela)[2];
        delete BSxHFxAngela;
        cout << "Count without dynamic list: " << NPC::getactiveCount() << endl << endl;
        //
        
        // Check exception
        auto checkError = [](const string& label, auto func) {
            try {
                func();
                assert(false);
            } catch (const invalid_argument& e) {
                cout << "Test [" << label << "] Not Passed: " << e.what() << endl;
            }
        };

        checkError("Age",     [&](){ Roland.seta(-10); });
        checkError("thirst",     [&](){ Roland.setthirst(-10); });
        checkError("hunger",     [&](){ Roland.sethunger(-10); });
        checkError("cash",    [&](){ Roland.setcash(-10); });
        checkError("Mood",    [&](){ Roland.setcurrentMood("Baka"); });
        checkError("weather", [&](){ Roland.setfavweather("Dusty"); });
    //
         } // Class uždarymas, kad activuoti desktruktori
    } // Try block uždarymas
    
    catch (const exception& e) {
        cerr << "CRITICAL ERROR: " << e.what() << endl;
    }
    
    catch (...) {
        cerr << "Unexpected ERROR occured: " << endl;
    }

    cout << "Final NPC count in memory: " << NPC::getactiveCount() << endl;
    assert(NPC::getactiveCount() == 0);
    return 0;
}