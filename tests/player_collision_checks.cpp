#include "Member1_Core/WindowManager.h"
#include "Member1_Core/Scene1Builder.h"
#include "Member2_NavigationUI/Player.h"
#include "Member2_NavigationUI/InputManager.h"
#include "Member2_NavigationUI/Camera.h"
#include "Member3_LightingHorror/HorrorController.h"
#include "Member4_InteractionsScene2/Scene2Builder.h"
#include "Member4_InteractionsScene2/InteractionSystem.h"

#include <array>
#include <cmath>
#include <iostream>
#include <vector>

// Test-only keyboard state. Link this target without InputManager.cpp.
// It exercises Player::update without sending keys to the user's desktop.
std::array<bool, InputManager::MAX_KEYS> held{};
void InputManager::update(GLFWwindow*) {}
bool InputManager::isKeyDown(int key) const
{
    return key >= 0 && key < MAX_KEYS && held[key];
}
bool InputManager::isKeyJustPressed(int) const { return false; }

int failures = 0;
void check(bool condition, const std::string& label)
{
    std::cout << (condition ? "PASS: " : "FAIL: ") << label << "\n";
    if (!condition) failures++;
}
bool same(glm::vec3 a, glm::vec3 b)
{
    return glm::length(a-b) < 0.001f;
}
CollisionBox box(glm::vec3 minimum, glm::vec3 maximum)
{
    CollisionBox result;
    result.minimum = minimum;
    result.maximum = maximum;
    return result;
}

void movementChecks(Player& player, const InputManager& input)
{
    SceneBounds room{-20,20,-20,20};
    std::vector<CollisionBox> wall{box({-10,0,-.05f},{10,2,.05f})};
    int rates[3] = {30,60,144};
    for (int i=0;i<3;i++) {
        player.resetToSpawn({0,0,3},-90);
        held.fill(false); held[GLFW_KEY_W] = true;
        for (int frame=0;frame<rates[i];frame++) player.update(input,1.0f/rates[i],room,false);
        check(same(player.getPosition(),{0,0,-2}),"Free movement stays time-based at "+std::to_string(rates[i])+" FPS");
        player.resetToSpawn({0,0,2},-90);
        for (int frame=0;frame<rates[i]*2;frame++) player.update(input,1.0f/rates[i],room,false,wall);
        float z=player.getPosition().z;
        check(z>=.499f && z<.61f,"Thin wall stops the full character at "+std::to_string(rates[i])+" FPS");
    }
    player.resetToSpawn({0,0,2},-90);
    player.update(input,2.0f,room,false,wall);
    check(player.getPosition().z>=.499f,"A two-second frame cannot tunnel through a thin wall");

    player.resetToSpawn({-3,0,1},-90);
    held[GLFW_KEY_D] = true;
    for (int i=0;i<60;i++) player.update(input,1.0f/60,room,false,wall);
    check(player.getPosition().x>.4f && player.getPosition().z>=.499f,"Diagonal movement slides along the obstacle");
    held.fill(false); held[GLFW_KEY_S] = true;
    player.update(input,1,room,false,wall);
    check(player.getPosition().z>5,"Player can move away from a blocked edge");

    std::vector<CollisionBox> crate{box({-1,0,-1},{1,2,1})};
    glm::vec3 starts[4]={{0,0,3},{0,0,-3},{3,0,0},{-3,0,0}};
    float yaws[4]={-90,90,180,0};
    held.fill(false); held[GLFW_KEY_W] = true;
    for (int side=0;side<4;side++) {
        player.resetToSpawn(starts[side],yaws[side]);
        player.update(input,2,room,false,crate);
        glm::vec3 position=player.getPosition();
        check(!Collision::isBlocked(position,.45f,crate) && glm::length(position)<1.6f,
            "Model blocks approach from side "+std::to_string(side));
    }
    SceneBounds smallRoom{-3,3,-3,3};
    player.resetToSpawn({0,0,0},0);
    player.update(input,2,smallRoom,false);
    check(std::abs(player.getPosition().x-2.55f)<.001f,"Room bounds still include the character radius");
    glm::vec3 before=player.getPosition();
    player.update(input,1,room,true,crate);
    check(same(before,player.getPosition()),"Interaction movement lock still works");

    held.fill(false);
    player.resetToSpawn({.9f,0,0},0);
    player.update(input,1.0f/60,room,false,crate);
    check(!Collision::isBlocked(player.getPosition(),.45f,crate),"An overlapping moving prop does not trap the player inside it");
    std::vector<CollisionBox> overhead{box({-1,2.1f,-1},{1,3,1})};
    player.resetToSpawn({0,0,0},0);
    player.update(input,1.0f/60,room,false,overhead);
    check(same(player.getPosition(),{0,0,0}),"A solid above the player's head does not block the floor");

    SceneObject object;
    std::vector<SceneObject> objects{object};
    CollisionBox source=box({-1,0,-2},{1,2,2});
    source.objectIndex=0;
    objects[0].interactionOffset.position={3,0,0};
    std::vector<CollisionBox> moving=Collision::getWorldBoxes({source},objects);
    check(same(moving[0].minimum,{2,0,-2}) && same(moving[0].maximum,{4,2,2}),"Collision box follows an interaction translation");
    objects[0].horrorOffset.rotationDeg.y=90;
    objects[0].horrorOffset.scale={2,2,2};
    moving=Collision::getWorldBoxes({source},objects);
    check(same(moving[0].minimum,{-1,0,-2}) && same(moving[0].maximum,{7,4,2}),"Collision box follows horror rotation and scaling");
}

void sceneChecks(Scene& scene, std::vector<CollisionBox> boxes, Player& player, const InputManager& input)
{
    std::vector<CollisionBox> world=Collision::getWorldBoxes(boxes,scene.objects);
    check(!Collision::isBlocked(scene.playerSpawn,.45f,world),scene.name+" spawn is clear");
    for (unsigned int i=0;i<world.size();i++) {
        glm::vec3 centre=(world[i].minimum+world[i].maximum)*.5f;
        centre.y=0;
        check(Collision::isBlocked(centre,.45f,world),scene.name+" solid box "+std::to_string(i)+" blocks its interior");
    }

    // Flood-fill the actual walkable floor with a full-size visitor footprint.
    float spacing=.25f;
    float minX=scene.bounds.minX+.45f;
    float minZ=scene.bounds.minZ+.45f;
    int width=static_cast<int>((scene.bounds.maxX-.45f-minX)/spacing)+1;
    int depth=static_cast<int>((scene.bounds.maxZ-.45f-minZ)/spacing)+1;
    std::vector<int> visited(width*depth,0);
    int startX=static_cast<int>(std::round((scene.playerSpawn.x-minX)/spacing));
    int startZ=static_cast<int>(std::round((scene.playerSpawn.z-minZ)/spacing));
    std::vector<int> queue;
    int start=startZ*width+startX;
    queue.push_back(start); visited[start]=1;
    int offsetsX[4]={1,-1,0,0};
    int offsetsZ[4]={0,0,1,-1};
    for (unsigned int next=0;next<queue.size();next++) {
        int x=queue[next]%width;
        int z=queue[next]/width;
        for (int side=0;side<4;side++) {
            int nx=x+offsetsX[side],nz=z+offsetsZ[side];
            if (nx<0 || nz<0 || nx>=width || nz>=depth) continue;
            int index=nz*width+nx;
            if (visited[index]) continue;
            glm::vec3 position(minX+nx*spacing,0,minZ+nz*spacing);
            if (Collision::isBlocked(position,.45f,world)) continue;
            visited[index]=1; queue.push_back(index);
        }
    }
    InteractionSystem interactions;
    std::vector<int> reachable(scene.interactables.size(),0);
    for (unsigned int i=0;i<queue.size();i++) {
        glm::vec3 position(minX+(queue[i]%width)*spacing,0,minZ+(queue[i]/width)*spacing);
        for (unsigned int item=0;item<scene.interactables.size();item++) {
            if (reachable[item]) continue;
            const Interactable& config=scene.interactables[item];
            glm::vec3 target=scene.objects[config.objectIndex].baseTransform.position+config.targetOffset;
            float yaw=glm::degrees(std::atan2(target.z-position.z,target.x-position.x));
            player.resetToSpawn(position,yaw);
            if (interactions.findBestTarget(scene,player)==static_cast<int>(item)) reachable[item]=1;
        }
    }
    for (unsigned int i=0;i<reachable.size();i++)
        check(reachable[i]!=0,scene.name+" has a reachable interaction: "+scene.interactables[i].promptLabel);

    if (scene.findObjectIndex("s1_entrance_arch")>=0) {
        held.fill(false); held[GLFW_KEY_W]=true;
        player.resetToSpawn({0,0,10},-90);
        player.update(input,1,scene.bounds,false,world);
        check(player.getPosition().z<6,"Player walks through the entrance gateway");
        player.resetToSpawn({-5,0,10},-90);
        player.update(input,1,scene.bounds,false,world);
        check(player.getPosition().z>=9.049f,"Front fence is solid outside the gateway");
        held.fill(false);
        check(!Collision::isBlocked({1.5f,0,-10.5f},.45f,world),"Arcade door approach remains clear");
    }
    HorrorController horror;
    horror.toggle(scene);
    horror.update(.1f,scene);
    world=Collision::getWorldBoxes(boxes,scene.objects);
    player.resetToSpawn(scene.playerSpawn,scene.playerYawDeg);
    held.fill(false);
    player.update(input,1.0f/60,scene.bounds,false,world);
    check(!Collision::isBlocked(player.getPosition(),.45f,world),scene.name+" can settle safely with horror transforms active");
    horror.toggle(scene);
}

int main()
{
    if (!glfwInit()) return 2;
    glfwWindowHint(GLFW_VISIBLE,GLFW_FALSE);
    WindowManager window;
    if (!window.initialize(1280,720,"Player collision checks")) return 2;
    InputManager input;
    Player player;
    check(player.loadCharacter(),"Actual visitor loads for full-size collision checks");
    movementChecks(player,input);
    Scene hall=Scene1Builder::build();
    sceneChecks(hall,Scene1Builder::buildCollisionBoxes(hall),player,input);
    Scene arcade=Scene2Builder::build();
    sceneChecks(arcade,Scene2Builder::buildCollisionBoxes(arcade),player,input);
    check(glGetError()==GL_NO_ERROR,"No OpenGL errors loading both scenes");
    std::cout << "Failures: " << failures << "\n";
    return failures==0?0:1;
}
