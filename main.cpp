#include "Game.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

int main()
{
    glfwInit();

    GLFWwindow* window =
        glfwCreateWindow(
            1280,
            720,
            "Last Haven",
            nullptr,
            nullptr);

    glfwMakeContextCurrent(window);

    gladLoadGL();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui_ImplGlfw_InitForOpenGL(
        window,
        true);

    ImGui_ImplOpenGL3_Init(
        "#version 130");

    Game game;

    bool gameStarted = false;
    bool openAssignJobPopup = false;

    int selectedSurvivor = 0;
    int selectedSurvivorForJob = -1;

    int selectedBuilding = -1;

    int selectedExpeditionSurvivor = -1;

    static int selectedLocation = 0;

    glClearColor(
        0.08f,
        0.08f,
        0.10f,
        1.0f);

    while(!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if(!gameStarted)
        {
            ImGui::SetNextWindowSize(
                ImVec2(400, 300),
                ImGuiCond_Always);

            ImGui::Begin(
                "LAST HAVEN",
                nullptr,
                ImGuiWindowFlags_NoResize);

            ImGui::Spacing();
            ImGui::Spacing();

            if(ImGui::Button(
                "New Game",
                ImVec2(300, 50)))
            {
                game = Game();
                gameStarted = true;
            }

            ImGui::Spacing();

            if(ImGui::Button(
                "Load Game",
                ImVec2(300, 50)))
            {
                game.LoadGame();
                gameStarted = true;
            }

            ImGui::Spacing();

            if(ImGui::Button(
                "Exit",
                ImVec2(300, 50)))
            {
                glfwSetWindowShouldClose(
                    window,
                    true);
            }

            ImGui::End();
        }
        else
        {
            ImGui::SetNextWindowSize(
                ImVec2(900, 650),
                ImGuiCond_FirstUseEver);

            ImGui::Begin("LAST HAVEN");

            ImGui::Text(
                "Day: %d",
                game.GetDay());

            ImGui::SameLine();

            ImGui::Text(
                "Shelter Level: %d",
                game.GetShelterLevel());

            ImGui::Separator();

            Resources& r =
                game.GetResources();

            Buildings& b =
                game.GetBuildings();

            // Resources
            if(ImGui::CollapsingHeader(
                "Resources",
                ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::Text(
                    "Food: %d",
                    r.food);

                ImGui::Text(
                    "Medicine: %d",
                    r.medicine);

                ImGui::Text(
                    "Materials: %d",
                    r.materials);

                ImGui::Text(
                    "Ammo: %d",
                    r.ammo);
            }

            // Survivors
            if(ImGui::CollapsingHeader(
                "Survivors",
                ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::BeginChild(
                    "SurvivorList",
                    ImVec2(250,300),
                    true);

                for(int i = 0;
                    i < game.GetSurvivors().size();
                    i++)
                {
                    auto& s =
                        game.GetSurvivors()[i];

                    if(ImGui::Selectable(
                        s.name.c_str(),
                        selectedSurvivor == i))
                    {
                        selectedSurvivor = i;
                    }
                }

                ImGui::EndChild();

                ImGui::SameLine();

                ImGui::BeginChild(
                    "SurvivorDetails",
                    ImVec2(0,300),
                    true);

                if(selectedSurvivor >= 0 &&
                selectedSurvivor <
                game.GetSurvivors().size())
                {
                    auto& s =
                        game.GetSurvivors()[selectedSurvivor];

                    ImGui::Text(
                        "%s",
                        s.name.c_str());

                    ImGui::Separator();

                    ImGui::Text(
                        "Age: %d",
                        s.age);

                    ImGui::Text(
                        "Background: %s",
                        s.background.c_str());

                    ImGui::Text(
                        "Job: %s",
                        s.job.c_str());

                    ImGui::Separator();

                    ImGui::Text(
                        "Health: %d",
                        s.health);

                    ImGui::Text(
                        "Morale: %d",
                        s.morale);

                    ImGui::Text(
                        "Energy: %d",
                        s.energy);

                    ImGui::Separator();

                    ImGui::Text(
                        "Combat: %d",
                        s.combat);

                    ImGui::Text(
                        "Intellect: %d",
                        s.intellect);

                    ImGui::Text(
                        "Work Rate: %d",
                        s.workRate);

                    ImGui::Separator();

                    ImGui::Text(
                        "Skills");

                    ImGui::BulletText(
                        "Strength: %d",
                        s.strength);

                    ImGui::BulletText(
                        "Agility: %d",
                        s.agility);

                    ImGui::BulletText(
                        "Shooting: %d",
                        s.shooting);

                    ImGui::BulletText(
                        "Cooking: %d",
                        s.cooking);

                    ImGui::BulletText(
                        "Engineering: %d",
                        s.engineering);

                    ImGui::BulletText(
                        "Scavenging: %d",
                        s.scavenging);

                    ImGui::Separator();

                    if(ImGui::Button(
                        "Assign Job",
                        ImVec2(180,40)))
                    {
                        selectedSurvivorForJob =
                            selectedSurvivor;

                        openAssignJobPopup = true;
                    }
                }

                ImGui::EndChild();

                if(openAssignJobPopup)
                {
                    ImGui::OpenPopup(
                        "AssignJob");

                    openAssignJobPopup = false;
                }
            }
            
            // Buildings
            if(ImGui::CollapsingHeader(
                "Buildings",
                ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::BeginChild(
                    "BuildingList",
                    ImVec2(250,250),
                    true);

               bool hasBuilding =
                    b.farm > 0 ||
                    b.clinic > 0 ||
                    b.wall > 0 ||
                    b.watchTower > 0 ||
                    b.armory > 0 ||
                    b.radioTower > 0 ||
                    b.workshop > 0 ||
                    b.kitchen > 0 ||
                    b.dormitory > 0 ||
                    b.garage > 0 ||
                    b.warehouse > 0;

                if(!hasBuilding)
                {
                    ImGui::TextColored(
                        ImVec4(1,1,0,1),
                        "No buildings constructed.");
                }

                if(b.farm > 0)
                {
                    if(ImGui::Selectable(
                        "Farm",
                        selectedBuilding == 0))
                    {
                        selectedBuilding = 0;
                    }
                }

                if(b.clinic > 0)
                {
                    if(ImGui::Selectable(
                        "Clinic",
                        selectedBuilding == 1))
                    {
                        selectedBuilding = 1;
                    }
                }

                if(b.wall > 0)
                {
                    if(ImGui::Selectable(
                        "Wall",
                        selectedBuilding == 2))
                    {
                        selectedBuilding = 2;
                    }
                }

                if(b.watchTower > 0)
                {
                    if(ImGui::Selectable(
                        "Watch Tower",
                        selectedBuilding == 3))
                    {
                        selectedBuilding = 3;
                    }
                }

                if(b.armory > 0)
                {
                    if(ImGui::Selectable(
                        "Armory",
                        selectedBuilding == 4))
                    {
                        selectedBuilding = 4;
                    }
                }

                if(b.radioTower > 0)
                {
                    if(ImGui::Selectable(
                        "Radio Tower",
                        selectedBuilding == 5))
                    {
                        selectedBuilding = 5;
                    }
                }

                if(b.workshop > 0)
                {
                    if(ImGui::Selectable(
                        "Workshop",
                        selectedBuilding == 6))
                    {
                        selectedBuilding = 6;
                    }
                }

                if(b.kitchen > 0)
                {
                    if(ImGui::Selectable(
                        "Kitchen",
                        selectedBuilding == 7))
                    {
                        selectedBuilding = 7;
                    }
                }

                if(b.dormitory > 0)
                {
                    if(ImGui::Selectable(
                        "Dormitory",
                        selectedBuilding == 8))
                    {
                        selectedBuilding = 8;
                    }
                }

                if(b.garage > 0)
                {
                    if(ImGui::Selectable(
                        "Garage",
                        selectedBuilding == 9))
                    {
                        selectedBuilding = 9;
                    }
                }

                if(b.warehouse > 0)
                {
                    if(ImGui::Selectable(
                        "Warehouse",
                        selectedBuilding == 10))
                    {
                        selectedBuilding = 10;
                    }
                }

                ImGui::EndChild();

                ImGui::SameLine();

                ImGui::BeginChild(
                    "BuildingDetails",
                    ImVec2(0,250),
                    true);

                ImGui::Text("Building Information");

                ImGui::Separator();

                if(!hasBuilding)
                {
                    ImGui::TextWrapped(
                        "Construct your first building to expand the shelter.");
                }
                else if(selectedBuilding == -1)
                {
                    ImGui::Text(
                        "Select a building.");
                }

                if(selectedBuilding == 0)
                {
                    int cost = 10 * (b.farm + 1);

                    ImGui::Text("Farm");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.farm);

                    ImGui::Text(
                        "Food Production: +%d/day",
                        b.farm * 5);

                    ImGui::Text(
                        "Next Level: +%d/day",
                        (b.farm + 1) * 5);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Produces food for the shelter.");

                    if(ImGui::Button("Upgrade Farm"))
                    {
                        game.UpgradeFarm();
                    }
                }
                else if(selectedBuilding == 1)
                {
                    int cost = 15 * (b.clinic + 1);

                    ImGui::Text("Clinic");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.clinic);

                    ImGui::Text(
                        "Healing: +%d HP/day",
                        b.clinic * 2);

                    ImGui::Text(
                        "Next Level: +%d HP/day",
                        (b.clinic + 1) * 2);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Heals injured survivors.");

                    if(ImGui::Button("Upgrade Clinic"))
                    {
                        game.UpgradeClinic();
                    }
                }
                else if(selectedBuilding == 2)
                {
                    int cost = 20 * (b.wall + 1);

                    ImGui::Text("Wall");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.wall);

                    ImGui::Text(
                        "Defense Bonus: +%d",
                        b.wall * 10);

                    ImGui::Text(
                        "Next Level: +%d",
                        (b.wall + 1) * 10);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Primary defense against zombie attacks.");

                    if(ImGui::Button("Upgrade Wall"))
                    {
                        game.UpgradeWall();
                    }
                }
                else if(selectedBuilding == 3)
                {
                    int cost = 25 * (b.watchTower + 1);

                    ImGui::Text("Watch Tower");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.watchTower);

                    ImGui::Text(
                        "Detection Bonus: %d%%",
                        b.watchTower * 5);

                    ImGui::Text(
                        "Next Level: %d%%",
                        (b.watchTower + 1) * 5);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Spots incoming threats and improves defense.");

                    if(ImGui::Button("Upgrade Watch Tower"))
                    {
                        game.UpgradeWatchTower();
                    }
                }
                else if(selectedBuilding == 4)
                {
                    int cost = 25 * (b.armory + 1);

                    ImGui::Text("Armory");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.armory);

                    ImGui::Text(
                        "Combat Bonus: +%d",
                        b.armory * 5);

                    ImGui::Text(
                        "Next Level: +%d",
                        (b.armory + 1) * 5);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Stores weapons and trains defenders.");

                    if(ImGui::Button("Upgrade Armory"))
                    {
                        game.UpgradeArmory();
                    }
                }
                else if(selectedBuilding == 5)
                {
                    int cost = 25 * (b.radioTower + 1);

                    ImGui::Text("Radio Tower");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.radioTower);

                    ImGui::Text(
                        "Recruitment Bonus: %d%%",
                        b.radioTower * 5);

                    ImGui::Text(
                        "Next Level: %d%%",
                        (b.radioTower + 1) * 5);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Attracts new survivors.");

                    if(ImGui::Button("Upgrade Radio Tower"))
                    {
                        game.UpgradeRadioTower();
                    }
                }
                else if(selectedBuilding == 6)
                {
                    int cost = 20 * (b.workshop + 1);

                    ImGui::Text("Workshop");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.workshop);

                    ImGui::Text(
                        "Crafting Efficiency: %d%%",
                        b.workshop * 10);

                    ImGui::Text(
                        "Next Level: %d%%",
                        (b.workshop + 1) * 10);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Allows crafting and advanced construction.");

                    if(ImGui::Button("Upgrade Workshop"))
                    {
                        game.UpgradeWorkshop();
                    }
                }
                else if(selectedBuilding == 7)
                {
                    int cost = 15 * (b.kitchen + 1);

                    ImGui::Text("Kitchen");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.kitchen);

                    ImGui::Text(
                        "Morale Bonus: +%d",
                        b.kitchen * 2);

                    ImGui::Text(
                        "Next Level: +%d",
                        (b.kitchen + 1) * 2);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Improves food quality and morale.");

                    if(ImGui::Button("Upgrade Kitchen"))
                    {
                        game.UpgradeKitchen();
                    }
                }
                else if(selectedBuilding == 8)
                {
                    int cost = 20 * (b.dormitory + 1);

                    ImGui::Text("Dormitory");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.dormitory);

                    ImGui::Text(
                        "Energy Recovery: +%d",
                        b.dormitory * 5);

                    ImGui::Text(
                        "Next Level: +%d",
                        (b.dormitory + 1) * 5);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Provides better sleeping conditions.");

                    if(ImGui::Button("Upgrade Dormitory"))
                    {
                        game.UpgradeDormitory();
                    }
                }
                else if(selectedBuilding == 9)
                {
                    int cost = 30 * (b.garage + 1);

                    ImGui::Text("Garage");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.garage);

                    ImGui::Text(
                        "Expedition Safety: +%d%%",
                        b.garage * 5);

                    ImGui::Text(
                        "Next Level: +%d%%",
                        (b.garage + 1) * 5);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Provides vehicles and expedition support.");

                    if(ImGui::Button("Upgrade Garage"))
                    {
                        game.UpgradeGarage();
                    }
                }
                else if(selectedBuilding == 10)
                {
                    int cost = 20 * (b.warehouse + 1);

                    ImGui::Text("Warehouse");
                    ImGui::Separator();

                    ImGui::Text("Level: %d", b.warehouse);

                    ImGui::Text(
                        "Storage Capacity: +%d",
                        b.warehouse * 50);

                    ImGui::Text(
                        "Next Level: +%d",
                        (b.warehouse + 1) * 50);

                    ImGui::Text(
                        "Upgrade Cost: %d Materials",
                        cost);

                    ImGui::Text(
                        "Current Materials: %d",
                        r.materials);

                    ImGui::TextWrapped(
                        "Increases resource storage capacity.");

                    if(ImGui::Button("Upgrade Warehouse"))
                    {
                        game.UpgradeWarehouse();
                    }
                }

                Construction& c =
                    game.GetConstruction();

                if(c.active)
                {
                    ImGui::Separator();

                    ImGui::Text(
                        "Construction Progress");

                    ImGui::BulletText(
                        "Building: %s",
                        c.buildingName.c_str());

                    ImGui::BulletText(
                        "Days Remaining: %d",
                        c.daysRemaining);

                    ImGui::BulletText(
                        "Required Builders: %d",
                        c.requiredBuilders);
                }

                ImGui::EndChild();

                ImGui::Spacing();

                if(ImGui::Button(
                    "Construct New Building",
                    ImVec2(250,40)))
                {
                    ImGui::OpenPopup(
                        "Construct Building");
                }

            }

            // Event Log
            if(ImGui::CollapsingHeader(
                    "Event Log",
                    ImGuiTreeNodeFlags_DefaultOpen))
                {
                    for(auto& e :
                        game.GetEventLog())
                    {
                        ImGui::BulletText(
                            "%s",
                            e.c_str());
                    }
                }

                if(game.HasRecruitmentPending())
                {
                    ImGui::OpenPopup(
                        "Recruitment");
                }

                ImGui::Separator();

                if(ImGui::Button("Next Day"))
                {
                    game.NextDay();
                }

                ImGui::SameLine();

                if(ImGui::Button("Expedition"))
                {
                    ImGui::OpenPopup(
                        "ExpeditionMenu");
                }

                ImGui::SameLine();

                if(ImGui::BeginPopupModal(
                    "AssignJob",
                    NULL,
                    ImGuiWindowFlags_AlwaysAutoResize))
                {

                    ImGui::Text(
                        "Assign Job");

                    ImGui::Separator();

                    if(selectedSurvivorForJob >= 0)
                    {
                        auto& s =
                            game.GetSurvivors()
                            [selectedSurvivorForJob];

                        ImGui::Text(
                            "Survivor: %s",
                            s.name.c_str());

                        ImGui::Text(
                            "Current Job: %s",
                            s.job.c_str());

                        ImGui::Separator();
                    }

                    if(selectedSurvivorForJob != -1)
                    {
                        ImGui::Separator();

                        ImGui::Text(
                            "Selected: %s",
                            game.GetSurvivors()[selectedSurvivor]
                                .name.c_str());

                        if(ImGui::Button(
                            "Farmer",
                            ImVec2(150,40)))
                        {
                            game.AssignJob(
                                selectedSurvivorForJob,
                                "Farmer");

                            ImGui::CloseCurrentPopup();
                        }

                        if(ImGui::Button(
                            "Medic",
                            ImVec2(150,40)))
                        {
                            game.AssignJob(
                                selectedSurvivorForJob,
                                "Medic");

                            ImGui::CloseCurrentPopup();
                        }

                        if(ImGui::Button(
                            "Builder",
                            ImVec2(150,40)))
                        {
                            game.AssignJob(
                                selectedSurvivorForJob,
                                "Builder");

                            ImGui::CloseCurrentPopup();
                        }

                        if(ImGui::Button(
                            "Guard",
                            ImVec2(150,40)))
                        {
                            game.AssignJob(
                                selectedSurvivorForJob,
                                "Guard");

                            ImGui::CloseCurrentPopup();
                        }

                        if(ImGui::Button(
                            "Scavenger",
                            ImVec2(150,40)))
                        {
                            game.AssignJob(
                                selectedSurvivorForJob,
                                "Scavenger");

                            ImGui::CloseCurrentPopup();
                        }
                    }

                    ImGui::Separator();

                    if(ImGui::Button(
                        "Close",
                        ImVec2(150,40)))
                    {
                        selectedSurvivorForJob = -1;

                        ImGui::CloseCurrentPopup();
                    }

                    ImGui::EndPopup();
                }

            ImGui::SameLine();

            if(ImGui::Button("Exit To Menu"))
            {
                ImGui::OpenPopup("ExitMenu");
            }

            if(ImGui::BeginPopupModal(
                "ExitMenu",
                NULL,
                ImGuiWindowFlags_AlwaysAutoResize))
            {
                ImGui::Text(
                    "Leave current game?");

                ImGui::Separator();

                if(ImGui::Button(
                    "Save & Exit",
                    ImVec2(150,40)))
                {
                    game.SaveGame();

                    gameStarted = false;

                    ImGui::CloseCurrentPopup();
                }

                if(ImGui::Button(
                    "Exit Without Saving",
                    ImVec2(150,40)))
                {
                    gameStarted = false;

                    ImGui::CloseCurrentPopup();
                }

                if(ImGui::Button(
                    "Cancel",
                    ImVec2(150,40)))
                {
                    ImGui::CloseCurrentPopup();
                }

                ImGui::EndPopup();
            }

            if(ImGui::BeginPopupModal(
                "Recruitment",
                NULL,
                ImGuiWindowFlags_AlwaysAutoResize))
            {
                Survivor& r =
                    game.GetPendingRecruit();

                ImGui::Text(
                    "New Survivor Found");

                ImGui::Separator();

                ImGui::Text(
                     "%s",
                    r.name.c_str());

                ImGui::Separator();

                ImGui::Text(
                     "Age: %d",
                     r.age);

                ImGui::Text(
                     "Background: %s",
                     r.background.c_str());

                ImGui::Text(
                     "Current Job: %s",
                     r.job.c_str());

                ImGui::Separator();

                ImGui::Text(
                     "Health: %d",
                     r.health);

                ImGui::Text(
                     "Morale: %d",
                     r.morale);

                ImGui::Text(
                     "Energy: %d",
                     r.energy);

                ImGui::Separator();

                ImGui::Text(
                    "Combat: %d",
                    r.combat);

                ImGui::Text(
                    "Intellect: %d",
                    r.intellect);

                ImGui::Text(
                    "Work Rate: %d",
                    r.workRate);

                ImGui::Separator();

                ImGui::Text("Skills");

                ImGui::BulletText(
                    "Strength: %d",
                    r.strength);

                ImGui::BulletText(
                    "Agility: %d",
                    r.agility);

                ImGui::BulletText(
                    "Shooting: %d",
                    r.shooting);

                ImGui::BulletText(
                    "Cooking: %d",
                    r.cooking);

                ImGui::BulletText(
                    "Engineering: %d",
                    r.engineering);

                ImGui::BulletText(
                    "Scavenging: %d",
                    r.scavenging);

                ImGui::Separator();

                ImGui::Text(
                    "Trust Score: %d",
                    r.trustScore);

                ImGui::Spacing();

                if(ImGui::Button(
                    "Accept",
                    ImVec2(120,40)))
                {
                    game.AcceptRecruit();

                    ImGui::CloseCurrentPopup();
                }

                ImGui::SameLine();

                if(ImGui::Button(
                    "Reject",
                    ImVec2(120,40)))
                {
                    game.RejectRecruit();

                    ImGui::CloseCurrentPopup();
                }

                ImGui::EndPopup();
            }

            if(ImGui::BeginPopupModal(
                "ConstructBuilding",
                NULL,
                ImGuiWindowFlags_AlwaysAutoResize))
            {
                ImGui::Text(
                    "Construct New Building");

                ImGui::Separator();

                if(ImGui::Button(
                    "Farm"))
                {
                    game.StartConstruction(
                        "Farm");
                }

                if(ImGui::Button(
                    "Clinic"))
                {
                    game.StartConstruction(
                        "Clinic");
                }

                if(ImGui::Button(
                    "Wall"))
                {
                    game.StartConstruction(
                        "Wall");
                }

                if(ImGui::Button(
                    "Watch Tower"))
                {
                    game.StartConstruction(
                        "Watch Tower");
                }

                if(ImGui::Button(
                    "Armory"))
                {
                    game.StartConstruction(
                        "Armory");
                }

                if(ImGui::Button(
                    "Radio Tower"))
                {
                    game.StartConstruction(
                        "Radio Tower");
                }

                if(ImGui::Button(
                    "Workshop"))
                {
                    game.StartConstruction(
                        "Workshop");
                }

                if(ImGui::Button(
                    "Kitchen"))
                {
                    game.StartConstruction(
                        "Kitchen");
                }

                if(ImGui::Button(
                    "Dormitory"))
                {
                    game.StartConstruction(
                        "Dormitory");
                }

                if(ImGui::Button(
                    "Garage"))
                {
                    game.StartConstruction(
                        "Garage");
                }

                if(ImGui::Button(
                    "Warehouse"))
                {
                    game.StartConstruction(
                        "Warehouse");
                }

                ImGui::Separator();

                if(ImGui::Button(
                    "Close",
                    ImVec2(200,40)))
                {
                    ImGui::CloseCurrentPopup();
                }

                ImGui::EndPopup();
            }

            if(ImGui::BeginPopupModal(
                "ExpeditionMenu",
                NULL,
                ImGuiWindowFlags_AlwaysAutoResize))
            {
                ImGui::Text(
                    "Choose Expedition");

                ImGui::Separator();

                const char* locations[] =
                {
                    "Supermarket",
                    "Hospital",
                    "Police Station",
                    "Warehouse",
                    "Gas Station"
                };

                ImGui::Combo(
                    "Location",
                    &selectedLocation,
                    locations,
                    IM_ARRAYSIZE(locations));

                ImGui::Separator();

                ImGui::Text(
                    "Choose Survivor");

                for(int i = 0;
                    i < game.GetSurvivors().size();
                    i++)
                {
                    auto& s =
                        game.GetSurvivors()[i];

                    std::string label =
                        s.name +
                        " (" +
                        s.job +
                        ")";

                    if(ImGui::Button(
                        label.c_str(),
                        ImVec2(250,30)))
                    {
                        selectedExpeditionSurvivor = i;
                    }
                }

                ImGui::Separator();

                if(selectedExpeditionSurvivor != -1)
                {
                    ImGui::Text(
                        "Selected Survivor: %s",
                        game.GetSurvivors()
                            [selectedExpeditionSurvivor]
                            .name.c_str());
                }

                if(selectedExpeditionSurvivor != -1)
                {
                    auto& s =
                        game.GetSurvivors()
                        [selectedExpeditionSurvivor];

                    int successChance =
                        (s.combat +
                        s.scavenging +
                        s.agility) / 3;

                    ImGui::Separator();

                    ImGui::Text(
                        "Estimated Success: %d%%",
                        successChance);
                }

                ImGui::Separator();

                if(ImGui::Button(
                    "Launch Expedition",
                    ImVec2(220,40)))
                {
                    if(selectedExpeditionSurvivor != -1)
                    {
                        game.Expedition(
                            selectedExpeditionSurvivor,
                            selectedLocation);

                        selectedExpeditionSurvivor = -1;

                        ImGui::CloseCurrentPopup();
                    }
                }

                if(ImGui::Button(
                    "Cancel",
                    ImVec2(220,40)))
                {
                    ImGui::CloseCurrentPopup();
                }

                ImGui::EndPopup();
            }

            ImGui::End();
        }

        ImGui::Render();

        int w, h;

        glfwGetFramebufferSize(
            window,
            &w,
            &h);

        glViewport(
            0,
            0,
            w,
            h);

        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(
            ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();

    glfwDestroyWindow(window);

    glfwTerminate();

    return 0;
}