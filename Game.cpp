#include "Game.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <algorithm>


Game::Game()
{
    srand((unsigned)time(nullptr));

    recruitmentPending = false;

    day = 1;
    shelterLevel = 1;

    totalZombieAttacks = 0;
    totalRecruits = 0;
    totalExpeditions = 0;

    buildings.farm = 0;

    buildings.clinic = 0;

    buildings.wall = 0;
    buildings.watchTower = 0;
    buildings.armory = 0;

    buildings.radioTower = 0;

    buildings.workshop = 0;

    buildings.kitchen = 0;
    buildings.dormitory = 0;

    buildings.garage = 0;
    buildings.warehouse = 0;

    construction.active = false;
    construction.daysRemaining = 0;
    construction.requiredBuilders = 0;

    resources.food = 50;
    resources.medicine = 10;
    resources.materials = 20;
    resources.ammo = 30;

    survivors.clear();

    // 1 Doctor wajib
    survivors.push_back(
        GenerateRandomSurvivor(true)
    );

    // 4 survivor biasa
    for(int i = 0; i < 4; i++)
    {
        survivors.push_back(
            GenerateRandomSurvivor()
        );
    }

    eventLog.push_back(
        "Shelter established."
    );
}

void Game::BuildFarm()
{
    if(resources.materials >= 10)
    {
        resources.materials -= 10;

        buildings.farm++;

        eventLog.push_back(
            "Built Farm."
        );
    }
}

void Game::BuildClinic()
{
    if(resources.materials >= 15)
    {
        resources.materials -= 15;

        buildings.clinic++;

        eventLog.push_back(
            "Built Clinic."
        );
    }
}

void Game::BuildWatchTower()
{
    if(resources.materials >= 20)
    {
        resources.materials -= 20;

        buildings.watchTower++;

        eventLog.push_back(
            "Built Watch Tower."
        );
    }
}

void Game::BuildRadioTower()
{
    if(resources.materials >= 25)
    {
        resources.materials -= 25;

        buildings.radioTower++;

        eventLog.push_back(
            "Built Radio Tower."
        );
    }
}

void Game::UpgradeFarm()
{
    int cost =
        10 * (buildings.farm + 1);

    if(resources.materials < cost)
        return;

    resources.materials -= cost;

    buildings.farm++;

    eventLog.push_back(
        "Farm upgraded.");
}

void Game::UpgradeClinic()
{
    int cost =
        15 * (buildings.clinic + 1);

    if(resources.materials < cost)
        return;

    resources.materials -= cost;

    buildings.clinic++;

    eventLog.push_back(
        "Clinic upgraded.");
}

void Game::UpgradeWall()
{
    int cost =
        20 * (buildings.wall + 1);

    if(resources.materials < cost)
        return;

    resources.materials -= cost;

    buildings.wall++;

    eventLog.push_back(
        "Wall upgraded.");
}

void Game::UpgradeShelter()
{
    if(resources.materials >= 50)
    {
        resources.materials -= 50;

        shelterLevel++;

        eventLog.push_back(
            "Shelter upgraded to level " +
            std::to_string(
                shelterLevel)
        );
    }
}

void Game::UpgradeArmory()
{
    int cost = 25 * (buildings.armory + 1);

    if(resources.materials >= cost)
    {
        resources.materials -= cost;
        buildings.armory++;

        eventLog.push_back(
            "Armory upgraded to Lv." +
            std::to_string(buildings.armory));
    }
}

void Game::UpgradeWorkshop()
{
    int cost = 20 * (buildings.workshop + 1);

    if(resources.materials >= cost)
    {
        resources.materials -= cost;
        buildings.workshop++;

        eventLog.push_back(
            "Workshop upgraded to Lv." +
            std::to_string(buildings.workshop));
    }
}

void Game::UpgradeKitchen()
{
    int cost = 15 * (buildings.kitchen + 1);

    if(resources.materials >= cost)
    {
        resources.materials -= cost;
        buildings.kitchen++;

        eventLog.push_back(
            "Kitchen upgraded to Lv." +
            std::to_string(buildings.kitchen));
    }
}

void Game::UpgradeDormitory()
{
    int cost = 20 * (buildings.dormitory + 1);

    if(resources.materials >= cost)
    {
        resources.materials -= cost;
        buildings.dormitory++;

        eventLog.push_back(
            "Dormitory upgraded to Lv." +
            std::to_string(buildings.dormitory));
    }
}

void Game::UpgradeGarage()
{
    int cost = 30 * (buildings.garage + 1);

    if(resources.materials >= cost)
    {
        resources.materials -= cost;
        buildings.garage++;

        eventLog.push_back(
            "Garage upgraded to Lv." +
            std::to_string(buildings.garage));
    }
}

void Game::UpgradeWarehouse()
{
    int cost = 20 * (buildings.warehouse + 1);

    if(resources.materials >= cost)
    {
        resources.materials -= cost;
        buildings.warehouse++;

        eventLog.push_back(
            "Warehouse upgraded to Lv." +
            std::to_string(buildings.warehouse));
    }
}

void Game::UpgradeWatchTower()
{
    int cost =
        25 * (buildings.watchTower + 1);

    if(resources.materials >= cost)
    {
        resources.materials -= cost;

        buildings.watchTower++;

        eventLog.push_back(
            "Watch Tower upgraded to Lv." +
            std::to_string(
                buildings.watchTower));
    }
}

void Game::UpgradeRadioTower()
{
    int cost =
        25 * (buildings.radioTower + 1);

    if(resources.materials >= cost)
    {
        resources.materials -= cost;

        buildings.radioTower++;

        eventLog.push_back(
            "Radio Tower upgraded to Lv." +
            std::to_string(
                buildings.radioTower));
    }
}

void Game::StartConstruction(
    const std::string& building)
{
    if(construction.active)
    {
        eventLog.push_back(
            "Construction already in progress."
        );

        return;
    }

    int builders =
        GetBuilderCount();

    if(builders <= 0)
    {
        eventLog.push_back(
            "No Builder assigned."
        );

        return;
    }

    construction.active = true;

    construction.buildingName =
        building;

    construction.requiredBuilders = 1;

    construction.daysRemaining = 3;

    eventLog.push_back(
        building +
        " construction started."
    );
}

void Game::Expedition(
    int survivorIndex,
    int location)
{
    if(survivors.empty())
    {
        eventLog.push_back(
            "No survivors available."
        );
        return;
    }

    totalExpeditions++;

    if(survivorIndex < 0 ||
   survivorIndex >= (int)survivors.size())
    {
        return;
    }

    if(survivorIndex < 0 ||
       survivorIndex >= (int)survivors.size())
    {
        return;
    }

    Survivor& explorer =
        survivors[survivorIndex];

    int reward;

    switch(location)
    {
        case 0: // Supermarket
            reward = 0;
            break;

        case 1: // Hospital
            reward = 1;
            break;

        case 2: // Police Station
            reward = 3;
            break;

        case 3: // Warehouse
            reward = 2;
            break;

        default: // Gas Station
            reward =
                rand() % 4;
            break;
    }

    int danger =
    rand() % 100;

    danger -=
        buildings.garage * 5;

    if(danger < 0)
    {
        danger = 0;
    }

    int itemChance =
        rand() % 100;

    if(itemChance < 30)
    {
        Item pistol;

        pistol.name =
            "Pistol";

        pistol.combatBonus = 10;
        pistol.healthBonus = 0;

        inventory.push_back(
            pistol
        );

        eventLog.push_back(
            "Found Pistol."
        );
    }

    if(reward == 0)
    {
        int amount =
            5 + rand() % 16;

        resources.food += amount;

        eventLog.push_back(
            explorer.name +
            " found " +
            std::to_string(amount) +
            " food."
        );
    }
    else if(reward == 1)
    {
        int amount =
            2 + rand() % 8;

        resources.medicine += amount;

        eventLog.push_back(
            explorer.name +
            " found " +
            std::to_string(amount) +
            " medicine."
        );
    }
    else if(reward == 2)
    {
        int amount =
            5 + rand() % 16;

        resources.materials += amount;

        eventLog.push_back(
            explorer.name +
            " found " +
            std::to_string(amount) +
            " materials."
        );
    }
    else
    {
        int amount =
            3 + rand() % 10;

        resources.ammo += amount;

        eventLog.push_back(
            explorer.name +
            " found " +
            std::to_string(amount) +
            " ammo."
        );
    }

    if(danger < 20)
    {
        int damage =
            10 + rand() % 21;

        explorer.health -= damage;

        eventLog.push_back(
            explorer.name +
            " was injured."
        );

        if(explorer.health <= 0)
        {
            eventLog.push_back(
                explorer.name +
                " died during expedition."
            );

            survivors.erase(
                survivors.begin() +
                survivorIndex
            );
        }
    }
}

Survivor Game::GenerateRandomSurvivor(
    bool forceDoctor)
{
    std::string names[] =
    {
    "Alex","Emma","Ryan","Sarah","Daniel",
    "Olivia","Lucas","Sophia","Noah","Mia",
    "Ethan","Grace","Liam","Ava","James",
    "Charlotte","Benjamin","Amelia","Henry","Emily",

    "Logan","Harper","Jack","Ella","Sebastian",
    "Scarlett","Aiden","Victoria","Samuel","Hannah",
    "Matthew","Lily","David","Aria","Joseph",
    "Chloe","Andrew","Layla","Christopher","Zoey",

    "Joshua","Nora","Nathan","Mila","Isaac",
    "Penelope","Gabriel","Aurora","Dylan","Riley",
    "Julian","Addison","Levi","Lucy","Anthony",

    "Brooklyn","Lincoln","Natalie","Wyatt","Savannah",
    "Owen","Claire","Luke","Skylar","Isaiah",

    "Paisley","Hunter","Violet","Aaron","Bella",
    "Thomas","Stella","Charles","Hazel","Caleb",

    "Madison","Jonathan","Ellie","Christian","Anna",
    "Jeremiah","Caroline","Eli","Genesis","Adrian",

    "Kennedy","Colton","Samantha","Jordan","Maya",
    "Robert","Aaliyah","Dominic","Eva","Austin",

    "Autumn","Xavier","Nevaeh","Jaxon","Ruby",
    "Connor","Serenity","Angel","Alice","Parker"
    };

    std::string backgrounds[] =
    {
        "Doctor",
        "Farmer",
        "Engineer",
        "Mechanic",
        "Police Officer",
        "Soldier",
        "Teacher",
        "Chef",
        "Hunter",
        "Electrician",
        "Scientist",
        "Nurse",
        "Truck Driver",
        "Firefighter",
        "Construction Worker",
        "Programmer",
        "Student",
        "Security Guard",
        "Fisherman",
        "Businessman"
    };

    Survivor s;

    int bgCount =
    sizeof(backgrounds) /
    sizeof(backgrounds[0]);

    if(forceDoctor)
    {
        s.background = "Doctor";
    }
        else
    {
        s.background =
            backgrounds[rand() % bgCount];
    }

    // Default stats
    s.strength    = 30 + rand() % 41;
    s.agility     = 30 + rand() % 41;
    s.shooting    = 30 + rand() % 41;
    s.cooking     = 30 + rand() % 41;
    s.engineering = 30 + rand() % 41;
    s.scavenging  = 30 + rand() % 41;

    // Background bonus
    if(s.background == "Doctor")
    {
        s.intellect += 25;
        s.cooking += 5;
        s.strength -= 10;
    }

    else if(s.background == "Farmer")
    {
        s.workRate += 20;
        s.cooking += 15;
        s.scavenging += 10;
    }

    else if(s.background == "Engineer")
    {
        s.intellect += 20;
        s.engineering += 35;
        s.strength -= 5;
    }

    else if(s.background == "Mechanic")
    {
        s.engineering += 25;
        s.workRate += 15;
    }

    else if(s.background == "Police Officer")
    {
        s.combat += 20;
        s.shooting += 20;
        s.strength += 10;
    }

    else if(s.background == "Soldier")
    {
        s.combat += 30;
        s.shooting += 30;
        s.strength += 15;
        s.agility += 10;
    }

    else if(s.background == "Teacher")
    {
        s.intellect += 20;
        s.morale += 10;
    }

    else if(s.background == "Chef")
    {
        s.cooking += 40;
        s.workRate += 10;
    }

    else if(s.background == "Hunter")
    {
        s.shooting += 25;
        s.scavenging += 25;
        s.agility += 10;
    }

    else if(s.background == "Electrician")
    {
        s.engineering += 30;
        s.intellect += 10;
    }

    else if(s.background == "Scientist")
    {
        s.intellect += 35;
        s.engineering += 15;
        s.strength -= 10;
    }

    else if(s.background == "Nurse")
    {
        s.intellect += 15;
        s.workRate += 10;
    }

    else if(s.background == "Truck Driver")
    {
        s.strength += 15;
        s.workRate += 15;
    }

    else if(s.background == "Firefighter")
    {
        s.strength += 20;
        s.agility += 15;
        s.combat += 15;
    }

    else if(s.background == "Construction Worker")
    {
        s.strength += 25;
        s.workRate += 25;
        s.engineering += 10;
    }

    else if(s.background == "Programmer")
    {
        s.intellect += 25;
        s.engineering += 20;
        s.strength -= 10;
    }

    else if(s.background == "Student")
    {
        s.agility += 10;
        s.intellect += 10;
        s.energy += 15;
    }

    else if(s.background == "Security Guard")
    {
        s.combat += 15;
        s.shooting += 15;
    }

    else if(s.background == "Fisherman")
    {
        s.scavenging += 20;
        s.cooking += 10;
        s.workRate += 10;
    }

    else if(s.background == "Businessman")
    {
        s.intellect += 15;
        s.morale += 15;
    }

    s.strength =
    std::clamp(s.strength, 1, 100);

    s.agility =
        std::clamp(s.agility, 1, 100);

    s.shooting =
        std::clamp(s.shooting, 1, 100);

    s.cooking =
        std::clamp(s.cooking, 1, 100);

    s.engineering =
        std::clamp(s.engineering, 1, 100);

    s.scavenging =
        std::clamp(s.scavenging, 1, 100);

    s.intellect =
        std::clamp(s.intellect, 1, 100);

    s.combat =
        std::clamp(s.combat, 1, 100);

    s.workRate =
        std::clamp(s.workRate, 1, 100);

    int nameCount =
    sizeof(names) /
    sizeof(names[0]);

    s.name =
        names[rand() % nameCount];

    s.age =
        14 + rand() % 43;

    s.health =
        50 + rand() % 31;

    s.combat =
        20 + rand() % 81;

    s.intellect =
        20 + rand() % 81;

    s.workRate =
        20 + rand() % 81;

    s.strength =
        20 + rand() % 81;

    s.agility =
        20 + rand() % 81;

    s.shooting =
        20 + rand() % 81;

    s.cooking =
        20 + rand() % 81;

    s.engineering =
        20 + rand() % 81;

    s.scavenging =
        20 + rand() % 81;

    s.medical =
    20 + rand() % 11;

    if(forceDoctor)
    {
        s.medical =
            90 + rand() % 11;
    }

    s.morale = 100;

    s.energy = 100;

    s.trustScore = 0;

    s.recruited = true;

    s.job = "Unassigned";

    return s;
}

void Game::GenerateRecruitment()
{
    if(day <= 1)
    {
        return;
    }

    int chance =
        rand() % 100;

    chance -=
        buildings.radioTower * 5;

    if(chance > 10)
    {
        return;
    }

    bool isDoctor =
        (rand() % 100 < 5);

    Survivor recruit =
        GenerateRandomSurvivor(
            isDoctor);

    recruit.morale = 100;
    recruit.energy = 100;

    int realPower =
        (int)(
            recruit.combat * 0.3 +
            recruit.intellect * 0.2 +
            recruit.workRate * 0.3 +
            recruit.health * 0.2);

    int error =
        -20 + rand() % 41;

    recruit.trustScore =
        realPower + error;

    recruit.recruited = false;

    recruit.job = "Unassigned";

    pendingRecruit =
        recruit;

    recruitmentPending = true;

    eventLog.push_back(
        "A survivor is waiting outside."
    );
}

void Game::NextDay()
{
    day++;

    resources.food +=
        buildings.farm * 5;

    for(auto& s : survivors)
    {
        s.health +=
            buildings.clinic * 2;

        if(s.health > 100)
            s.health = 100;
    }

    int farmerCount = 0;

    for(auto& s : survivors)
    {
        if(s.job == "Farmer")
        {
            farmerCount++;
        }
    }

    resources.food +=
    farmerCount * 2;

    int doctorCount = 0;

    for(auto& s : survivors)
    {
        if(s.background == "Doctor")
        {
            doctorCount++;
        }
    }

    for(auto& s : survivors)
    {
        s.health +=
        doctorCount *
        (2 + buildings.clinic);

        if(s.health > 100)
        {
            s.health = 100;
        }
    }

    resources.food +=
    buildings.farm * 3;

    resources.food -=
        (int)survivors.size();

    if(resources.food < 0)
    {
        resources.food = 0;

        eventLog.push_back(
            "Food shortage!"
        );
    }
    else
    {
        eventLog.push_back(
            "Day " +
            std::to_string(day) +
            " completed."
        );
    }

     GenerateRecruitment();
        for(auto& s : survivors)
    {
        s.health +=
            buildings.clinic * 5;

        if(s.health > 100)
        {
            s.health = 100;
        }
    }

        if(construction.active)
    {
        construction.daysRemaining;

        if(construction.daysRemaining <= 0)
        {
            if(construction.buildingName ==
                "Farm")
            {
                buildings.farm = 1;
            }
            else if(construction.buildingName ==
                "Clinic")
            {
                buildings.clinic = 1;
            }
            else if(construction.buildingName ==
                "Wall")
            {
                buildings.wall = 1;
            }
            else if(construction.buildingName ==
                "Watch Tower")
            {
                buildings.watchTower = 1;
            }
            else if(construction.buildingName ==
                "Armory")
            {
                buildings.armory = 1;
            }
            else if(construction.buildingName ==
                "Radio Tower")
            {
                buildings.radioTower = 1;
            }
            else if(construction.buildingName ==
                "Workshop")
            {
                buildings.workshop = 1;
            }
            else if(construction.buildingName ==
                "Kitchen")
            {
                buildings.kitchen = 1;
            }
            else if(construction.buildingName ==
                "Dormitory")
            {
                buildings.dormitory = 1;
            }
            else if(construction.buildingName ==
                "Garage")
            {
                buildings.garage = 1;
            }
            else if(construction.buildingName ==
                "Warehouse")
            {
                buildings.warehouse = 1;
            }

            construction.active = false;

            eventLog.push_back(
                construction.buildingName +
                " completed."
            );
        }
    }

     ZombieAttack();

     RandomEvent();

     while(eventLog.size() > 20)
    {
        eventLog.erase(
            eventLog.begin()
        );
    }
}

void Game::AcceptRecruit()
{
    pendingRecruit.recruited = true;

    survivors.push_back(
        pendingRecruit
    );

    totalRecruits++;

    eventLog.push_back(
        pendingRecruit.name +
        " joined shelter."
    );

    recruitmentPending = false;
}

void Game::RejectRecruit()
{
    eventLog.push_back(
        pendingRecruit.name +
        " was rejected."
    );

    recruitmentPending = false;
}

void Game::AssignJob(
    int survivorIndex,
    const std::string& job)
{
    if(survivorIndex < 0 ||
       survivorIndex >= survivors.size())
    {
        return;
    }

    survivors[survivorIndex].job =
        job;

    eventLog.push_back(
        survivors[survivorIndex].name +
        " changed job to " +
        job
    );
}

void Game::ZombieAttack()
{
    int chance = rand() % 100;

    if(chance > 25)
        return;

    int zombiePower =
        20 + (day * 2);

    int shelterPower = 0;

    int guardBonus = 0;

    for(auto& s : survivors)
    {
        if(s.job == "Guard")
        {
            guardBonus += 15;
        }
    }

    for(auto& s : survivors)
    {
        shelterPower += s.combat;
    }

    shelterPower += resources.ammo;

    shelterPower += guardBonus;

    totalZombieAttacks++;

    eventLog.push_back(
        "Zombie attack!"
    );

    if(shelterPower >= zombiePower)
    {
        eventLog.push_back(
            "Shelter defended successfully."
        );

        resources.ammo -= 5;

        if(resources.ammo < 0)
            resources.ammo = 0;
    }
    else
    {
        eventLog.push_back(
            "Shelter defense failed."
        );

        resources.food =
            std::max(0,
            resources.food - 10);

        resources.materials =
            std::max(0,
            resources.materials - 5);

        if(!survivors.empty())
        {
            int victim =
                rand() % survivors.size();

            eventLog.push_back(
                survivors[victim].name +
                " died during attack."
            );

            survivors.erase(
                survivors.begin() + victim
            );
        }
    }
}

void Game::EquipItem()
{
    if(inventory.empty())
    {
        return;
    }

    if(survivors.empty())
    {
        return;
    }

    std::cout
        << "\n=== INVENTORY ===\n";

    for(size_t i = 0;
        i < inventory.size();
        i++)
    {
        std::cout
            << i
            << ". "
            << inventory[i].name
            << "\n";
    }

    int itemIndex;
    std::cin >> itemIndex;

    if(itemIndex < 0 ||
       itemIndex >= (int)inventory.size())
    {
        return;
    }

    std::cout
        << "\nChoose Survivor\n";

    for(size_t i = 0;
        i < survivors.size();
        i++)
    {
        std::cout
            << i
            << ". "
            << survivors[i].name
            << "\n";
    }

    int survivorIndex;
    std::cin >> survivorIndex;

    if(survivorIndex < 0 ||
       survivorIndex >= (int)survivors.size())
    {
        return;
    }

    survivors[survivorIndex].combat +=
        inventory[itemIndex].combatBonus;

    survivors[survivorIndex].health +=
        inventory[itemIndex].healthBonus;

    eventLog.push_back(
        survivors[survivorIndex].name +
        " equipped " +
        inventory[itemIndex].name
    );

    inventory.erase(
        inventory.begin() +
        itemIndex
    );
}

void Game::RandomEvent()
{
    int chance =
        rand() % 100;

    if(chance > 20)
        return;

    int eventType =
        rand() % 5;

    switch(eventType)
    {
        case 0:
        {
            int food =
                10 + rand() % 21;

            resources.food += food;

            eventLog.push_back(
                "Supply Drop: +" +
                std::to_string(food) +
                " Food"
            );
            break;
        }

        case 1:
        {
            int ammo =
                5 + rand() % 11;

            resources.ammo += ammo;

            eventLog.push_back(
                "Military Cache: +" +
                std::to_string(ammo) +
                " Ammo"
            );
            break;
        }

        case 2:
        {
            if(!survivors.empty())
            {
                int victim =
                    rand() % survivors.size();

                survivors[victim].health -= 20;

                eventLog.push_back(
                    "Disease Outbreak: " +
                    survivors[victim].name +
                    " got sick."
                );

                if(survivors[victim].health <= 0)
                {
                    eventLog.push_back(
                        survivors[victim].name +
                        " died from disease."
                    );

                    survivors.erase(
                        survivors.begin() + victim
                    );
                }
            }
            break;
        }

        case 3:
        {
            int materials =
                10 + rand() % 16;

            resources.materials += materials;

            eventLog.push_back(
                "Abandoned Warehouse: +" +
                std::to_string(materials) +
                " Materials"
            );
            break;
        }

        case 4:
        {
            int medicine =
                3 + rand() % 8;

            resources.medicine += medicine;

            eventLog.push_back(
                "Medical Shipment: +" +
                std::to_string(medicine) +
                " Medicine"
            );
            break;
        }
    }
}

void Game::SaveGame()
{
    std::ofstream save("save.txt");

    if(!save.is_open())
        return;

    save << day << "\n";
    save << shelterLevel << "\n";

    save << resources.food << "\n";
    save << resources.medicine << "\n";
    save << resources.materials << "\n";
    save << resources.ammo << "\n";

    save << buildings.farm << "\n";
    save << buildings.clinic << "\n";
    save << buildings.watchTower << "\n";
    save << buildings.radioTower << "\n";

    save << survivors.size() << "\n";

    for(auto& s : survivors)
    {
        save << s.name << "\n";
        save << s.age << "\n";
        save << s.health << "\n";
        save << s.combat << "\n";
        save << s.intellect << "\n";
        save << s.workRate << "\n";
        save << s.morale << "\n";
        save << s.energy << "\n";
        save << s.trustScore << "\n";
        save << s.recruited << "\n";
        save << s.background << "\n";
        save << s.job << "\n";
    }

    save.close();

    eventLog.push_back(
        "Game Saved."
    );
}

void Game::LoadGame()
{
    std::ifstream load("save.txt");

    if(!load.is_open())
        return;

    survivors.clear();

    load >> day;
    load >> shelterLevel;

    load >> resources.food;
    load >> resources.medicine;
    load >> resources.materials;
    load >> resources.ammo;

    load >> buildings.farm;
    load >> buildings.clinic;
    load >> buildings.watchTower;
    load >> buildings.radioTower;

    int count;

    load >> count;

    for(int i = 0; i < count; i++)
    {
        Survivor s;

        load.ignore();

        getline(load, s.name);

        load >> s.age;
        load >> s.health;
        load >> s.combat;
        load >> s.intellect;
        load >> s.workRate;
        load >> s.morale;
        load >> s.energy;
        load >> s.trustScore;
        load >> s.recruited;

        load.ignore();

        getline(
            load,
            s.background);

        load.ignore();

        getline(load, s.job);

        survivors.push_back(s);
    }

    load.close();

    eventLog.push_back(
        "Game Loaded."
    );
}

int Game::GetDay() const
{
    return day;
}

int Game::GetShelterLevel() const
{
    return shelterLevel;
}

int Game::GetZombieAttacks() const
{
    return totalZombieAttacks;
}

int Game::GetTotalRecruits() const
{
    return totalRecruits;
}

int Game::GetTotalExpeditions() const
{
    return totalExpeditions;
}

int Game::GetBuilderCount()
{
    int count = 0;

    for(auto& s : survivors)
    {
        if(s.job == "Builder")
        {
            count++;
        }
    }

    return count;
}

Resources& Game::GetResources()
{
    return resources;
}

Survivor& Game::GetPendingRecruit()
{
    return pendingRecruit;
}

std::vector<Survivor>& Game::GetSurvivors()
{
    return survivors;
}

std::vector<std::string>& Game::GetEventLog()
{
    return eventLog;
}

std::vector<Item>& Game::GetInventory()
{
    return inventory;
}

Buildings& Game::GetBuildings()
{
    return buildings;
}

Construction&
Game::GetConstruction()
{
    return construction;
}

bool Game::IsGameOver()
{
    if(survivors.empty())
    {
        return true;
    }

    return false;
}

bool Game::IsVictory()
{
    if(shelterLevel >= 5)
    {
        return true;
    }

    return false;
}

bool Game::HasRecruitmentPending()
{
    return recruitmentPending;
}
