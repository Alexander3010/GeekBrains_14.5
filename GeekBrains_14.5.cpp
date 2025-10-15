#include <iostream>;
#include <vector>;

// паттерн Команда
// 
// Receiver
class Buff {
private:
    std::string name;

public:
    Buff(const std::string& n)
        : name(n)
    {
    }

    void Activate()
    {
        std::cout << name << " is active " << std::endl;
    }

    void Deactivate()
    {
        std::cout << name << " is disabled " << std::endl;
    }
};

// Command interface
class Command {
public:
    virtual void execute() = 0;
};

// Concrete Command: Activate
class ActivateCommand : public Command {
private:
    Buff& CurrentBuff;

public:
    ActivateCommand(Buff& el)
        : CurrentBuff(el)
    {
    }

    void execute() { CurrentBuff.Activate(); }
};

// Concrete Command: Deactivate
class DeactivateCommand : public Command {
private:
    Buff& CurrentBuff;

public:
    DeactivateCommand(Buff& el)
        : CurrentBuff(el)
    {
    }

    void execute() { CurrentBuff.Deactivate(); }
};

// Invoker:
class BuffsSystem {
private:
    std::vector <Command*> commands;

public:
    void AddCommand(Command* cmd)
    {
        commands.push_back(cmd);
    }

    void UseCommand(int slot)
    {
        if (slot >= 0 && slot < commands.size()) {
            commands[slot]->execute();
        }
    }
};

void CommandDemonstration()
{
    Buff ClearMinded("Clear-Minded");
    Buff Evading("Evading");

    ActivateCommand ActivateClearMind(ClearMinded);
    DeactivateCommand DeactivateClearMind(ClearMinded);
    ActivateCommand ActivateEvading(Evading);
    DeactivateCommand DeactivateEvading(Evading);

    BuffsSystem BuffsPositiveSystem;

    BuffsPositiveSystem.AddCommand(&ActivateClearMind);
    BuffsPositiveSystem.AddCommand(&DeactivateClearMind);
    BuffsPositiveSystem.AddCommand(&ActivateEvading);
    BuffsPositiveSystem.AddCommand(&DeactivateEvading);

    BuffsPositiveSystem.UseCommand(0);
    BuffsPositiveSystem.UseCommand(3);
    BuffsPositiveSystem.UseCommand(1);
    BuffsPositiveSystem.UseCommand(2);
}

// паттерн Состояние
// 
// State Interface
class TurretState {
public:
    virtual void handle() = 0;
};

// Concrete States
class AttackState : public TurretState {
public:
    void handle() override
    {
        std::cout << "Turret attacks\n";
    }
};

class IDLEState : public TurretState {
public:
    void handle() override
    {
        std::cout << "Turret sleeps\n";
    }
};

class TargetingState : public TurretState {
public:
    void handle() override
    {
        std::cout << "Turret is aimed at the player\n";
    }
};

class Turret {
private:
    TurretState* state;

public:
    Turret()
        : state(new IDLEState())
    {
    }

    void setState(TurretState* newState)
    {
        delete state;
        state = newState;
    }

    void change() { state->handle(); }
};

void StateDemonstration()
{
    Turret turret;

    turret.change(); // Initial state: idle
    turret.setState(new TargetingState());
    turret.change();
    turret.setState(new AttackState());
    turret.change();
}

// паттерн Посетитель 
//
// Forward declarations
class TargetHit;
class AreaHit;

// Visitor interface
class HitVisitor {
public:
    virtual void visit(TargetHit& targetHit) = 0;
    virtual void visit(AreaHit& areaHit) = 0;
};

// Element interface
class HitType {
public:
    virtual void Accept(HitVisitor& visitor) = 0;
};

// Concrete Element
class TargetHit : public HitType {
public:
    void Accept(HitVisitor& visitor) override {
        visitor.visit(*this);
    }

    void Note() {
        std::cout << "Player get the target hit\n";
    }
};

// Concrete Element
class AreaHit : public HitType {
public:
    void Accept(HitVisitor& visitor) override {
        visitor.visit(*this);
    }

    void Note() {
        std::cout << "Player get the AOE hit\n";
    }
};

// Concrete Visitor
class FXVisitor : public HitVisitor {
public:
    void visit(TargetHit& targetHit) override {
        targetHit.Note();
        std::cout << "Spawn blood\n";
    }

    void visit(AreaHit& areaHit) override {
        areaHit.Note();
        std::cout << "Spawn smoke\n";
    }
};

// Concrete Visitor
class DamageVisitor : public HitVisitor {
public:
    void visit(TargetHit& targetHit) override {
        std::cout << "Calculating damage by target power\n";
    }

    void visit(AreaHit& areaHit) override {
        std::cout << "Calculating damage by AOE power and distance from hit\n";
    }
};

// Object Structure
class HitContainer {
public:
    void addHit(HitType* hitType) {
        Hits.push_back(hitType);
    }

    void applyHits(HitVisitor& visitor) {
        for (HitType* hitType : Hits) {
            hitType->Accept(visitor);
        }
    }

private:
    std::vector<HitType*> Hits;
};

void VisitorDemonstration() {
    TargetHit targetHit;
    AreaHit areaHit;

    HitContainer container;
    container.addHit(&targetHit);
    container.addHit(&areaHit);

    FXVisitor fxVisitor;
    DamageVisitor damageVisitor;

    container.applyHits(fxVisitor);
    container.applyHits(damageVisitor);
}

// паттерн Наблюдатель
//
class Observer {
public:
    virtual void update(float temperature, int idTemperature) = 0;
    virtual ~Observer() {}
};

class Subject {
public:
    virtual void registerObserver(Observer* observer) = 0;
    virtual void removeObserver(Observer* observer) = 0;
    virtual void notifyObservers() = 0;
    virtual ~Subject() {}
};

class WeatherStation : public Subject {
private:
    std::vector<Observer*> observers;
    float temperature;
    int idTemperature;

public:
    void registerObserver(Observer* observer) override {
        observers.push_back(observer);
    }

    void removeObserver(Observer* observer) override {
        observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
    }

    void notifyObservers() override {
        for (Observer* observer : observers) {
            observer->update(temperature, idTemperature);
        }
    }

    void setMeasurements(float temp, int idTemp) {
        temperature = temp;
        idTemperature = idTemp;
        notifyObservers(); // Notify all observers of the new data
    }
};

class Display : public Observer {
public:
    void update(float temperature, int idTemperature) override {
        std::cout << "Display: Temperature = " << temperature
            << "C, Id temperature = " << idTemperature << "\n";
    }
};

void ObserverDemonstration() {
    WeatherStation station;

    Display display1;
    Display display2;

    station.registerObserver(&display1);
    station.registerObserver(&display2);

    // First update
    station.setMeasurements(-70.f, -4);

    // Second update
    station.setMeasurements(-100.f, -6);
}

// паттерн Посредник
//
// forward declaration
class AirTrafficControlTower;

// Colleague Interface
class Airplane {
public:
    virtual void requestTakeoff() = 0;
    virtual void requestLanding() = 0;
    virtual void notifyAirTrafficControl(const std::string& message) = 0;
};

// Mediator Interface
class AirTrafficControlTower {
public:
    virtual void requestTakeoff(Airplane* airplane) = 0;
    virtual void requestLanding(Airplane* airplane) = 0;
};

// Concrete Colleague
class CommercialAirplane : public Airplane {
public:
    CommercialAirplane(AirTrafficControlTower* mediator) : mediator(mediator) {}

    void requestTakeoff() override {
        mediator->requestTakeoff(this);
    }

    void requestLanding() override {
        mediator->requestLanding(this);
    }

    void notifyAirTrafficControl(const std::string& message) override {
        std::cout << "Commercial Airplane: " << message << std::endl;
    }
private:
    AirTrafficControlTower* mediator;
};

// Concrete Mediator
class AirportControlTower : public AirTrafficControlTower {
public:
    void requestTakeoff(Airplane* airplane) override {
        // Logic for coordinating takeoff
        airplane->notifyAirTrafficControl("Requesting takeoff clearance.");
    }

    void requestLanding(Airplane* airplane) override {
        // Logic for coordinating landing
        airplane->notifyAirTrafficControl("Requesting landing clearance.");
    }
};

void MediatorDemonstration(){
    // Instantiate the Mediator (Airport Control Tower)
    AirTrafficControlTower* controlTower = new AirportControlTower();

    // Instantiate Concrete Colleagues (Commercial Airplanes)
    Airplane* airplane1 = new CommercialAirplane(controlTower);
    Airplane* airplane2 = new CommercialAirplane(controlTower);

    // Set up the association between Concrete Colleagues and the Mediator
    airplane1->requestTakeoff();
    airplane2->requestLanding();

    delete controlTower;
    delete airplane1;
    delete airplane2;
}

//

int main()
{
    std::string input;
    while (true) {
        std::cout << "\n\tEnter 1-5 to check pattern:\n1 - Command\n2 - State"
            << "\n3 - Visitor\n4 - Observer\n5 - Mediator\n6 - Exit\n";
        std::cin >> input;
        if (input == "1") {
            CommandDemonstration();
        }
        else if (input == "2") {
            StateDemonstration();
        }
        else if (input == "3") {
            VisitorDemonstration();
        }
        else if (input == "4") {
            ObserverDemonstration();
        }
        else if (input == "5") {
            MediatorDemonstration();
        }
        else if (input == "6") {
            return 0;
        }
        else {
            std::cout << "\nIncorrect values, please try again\n";
        }
    }
}
