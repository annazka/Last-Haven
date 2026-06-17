#pragma once

#include <string>
#include <vector>

struct Survivor
{
    std::string name;

    int age;

    int health;
    int combat;

    int intellect;
    int workRate;

    int morale;
    int energy;

    int trustScore;

    bool recruited;

    std::string job;
    std::string background;

    int strength;
    int agility;
    int shooting;
    int cooking;
    int engineering;
    int scavenging;
    int medical;
};

struct Resources
{
    int food;
    int medicine;
    int materials;
    int ammo;
};

struct Buildings
{
    // Food
    int farm;

    // Medical
    int clinic;

    // Defense
    int wall;
    int watchTower;
    int armory;

    // Recruitment
    int radioTower;

    // Production
    int workshop;

    // Survivor
    int kitchen;
    int dormitory;

    // Expedition
    int garage;
    int warehouse;

};

struct Construction
{
    std::string buildingName;

    int daysRemaining;
    int requiredBuilders;

    bool active;
};

struct Item
{
    std::string name;

    int combatBonus;
    int healthBonus;
};

class Game
{
private:
    int day;

    int shelterLevel;

    int totalZombieAttacks;
    int totalRecruits;
    int totalExpeditions;

    Resources resources;

    Buildings buildings;

    Construction construction;

    std::vector<Survivor> survivors;

    std::vector<std::string> eventLog;

    Survivor pendingRecruit;

    bool recruitmentPending;

public:
    Game();

    Survivor GenerateRandomSurvivor(
         bool forceDoctor = false);

    // Gameplay
    void NextDay();
    void GenerateRecruitment();
    void ZombieAttack();
    void SaveGame();
    void LoadGame();
    void Expedition(
        int survivorIndex,
        int location);
    void RandomEvent();
    void AssignJob();
    bool IsGameOver();
    bool IsVictory();
    void EquipItem();
    bool HasRecruitmentPending();
    void AcceptRecruit();
    void RejectRecruit();
    void BuildFarm();
    void BuildClinic();
    void BuildWatchTower();
    void BuildRadioTower();
    void UpgradeShelter();
    void AssignJob(
         int survivorIndex,
         const std::string& job);
    void UpgradeFarm();
    void UpgradeClinic();
    void UpgradeWall();
    void UpgradeWatchTower();
    void UpgradeRadioTower();
    void UpgradeArmory();
    void UpgradeWorkshop();
    void UpgradeKitchen();
    void UpgradeDormitory();
    void UpgradeGarage();
    void UpgradeWarehouse();
    void StartConstruction(
        const std::string& building);

        



    // Getter
    int GetDay() const;
    int GetShelterLevel() const;
    int GetZombieAttacks() const;
    int GetTotalRecruits() const;
    int GetTotalExpeditions() const;
    int GetBuilderCount();

    Resources& GetResources();

    Buildings& GetBuildings();

    Survivor& GetPendingRecruit();

    Construction& GetConstruction();

    std::vector<Survivor>& GetSurvivors();

    std::vector<std::string>& GetEventLog();

    std::vector<Item> inventory;

    std::vector<Item>& GetInventory();
};