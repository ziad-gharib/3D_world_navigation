#include <array>
#include "Shared/Types.h"
#define private public
#include "Member2_NavigationUI/InputManager.h"
#include "Member2_NavigationUI/Player.h"
#include "Member1_Core/Model.h"
#undef private
#include "Member2_NavigationUI/Camera.h"
#include "Member2_NavigationUI/UIManager.h"
#include "Member1_Core/Scene1Builder.h"
#include "Member1_Core/Shader.h"
#include "Member1_Core/Model.h"
#include "Member3_LightingHorror/LightManager.h"
#include "Member3_LightingHorror/HorrorController.h"
#include "Member4_InteractionsScene2/Scene2Builder.h"
#include "Member4_InteractionsScene2/InteractionSystem.h"
#include "Shared/Scene.h"
#include "Audio/AudioManager.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

int checks = 0;
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
    ++checks;
}
bool near(glm::vec3 a, glm::vec3 b, float tolerance=0.002f) { return glm::length(a-b)<tolerance; }
void settle(Camera& c, Player& p, const SceneBounds& b, float aspect=16.0f/9.0f) { c.update(1.0f,p,b,aspect); }
void capture(const std::string& name, int width, int height) {
    std::vector<unsigned char> pixels(width*height*3);
    glPixelStorei(GL_PACK_ALIGNMENT,1);
    glReadPixels(0,0,width,height,GL_RGB,GL_UNSIGNED_BYTE,pixels.data());
    std::ofstream out("build/member2-review/"+name+".ppm",std::ios::binary);
    out << "P6\n" << width << " " << height << "\n255\n";
    for (int y=height-1;y>=0;--y) out.write(reinterpret_cast<char*>(pixels.data()+y*width*3),width*3);
}
void checkInteractionFraming(Scene& scene, Player& player) {
    const char* ids[] = {"s1_ferris_wheel", "s1_sky_drop_seat", "s1_flying_swings_rotor",
        "s1_popcorn_lid", "s1_cotton_candy_floss", "s1_ticket_shutter"};
    const char* prefixes[] = {"s1_ferris_", "s1_sky_drop", "s1_flying_swings",
        "s1_popcorn_", "s1_cotton_candy", "s1_ticket_"};
    const glm::vec3 approaches[] = {{-7,0,-4.9f},{-.84f,0,-5.8f},{5.85f,0,-4.55f},
        {-7.6f,0,3.1f},{-7.6f,0,7.2f},{4.1f,0,6}};
    for(unsigned int index=0;index<scene.interactables.size();index++) {
        const auto& item=scene.interactables[index];
        const auto& object=scene.objects[item.objectIndex];
        std::string prefix=object.id;
        glm::vec3 target=object.baseTransform.position+item.targetOffset;
        glm::vec3 approach=target+glm::vec3(0,0,2.2f); approach.y=0;
        bool hall=false;
        for(int i=0;i<6;i++) if(object.id==ids[i]) {prefix=prefixes[i];approach=approaches[i];hall=true;}
        if(object.id=="s2_claw_machine") approach={-2.5f,0,.33f};
        if(object.id=="s2_king_julien") approach={2.2f,0,-.4f};
        float yaw=glm::degrees(std::atan2(target.z-approach.z,target.x-approach.x));
        player.resetToSpawn(approach,yaw);
        Camera camera; camera.update(0,player,scene.bounds,1280.0f/720);
        InteractionSystem system;
        require(system.tryInteract(scene,player,camera),"framing check triggers actual interaction");
        float phases[]={.20f,.60f,.85f}; float previous=0;
        for(int phase=0;phase<3;phase++) {
            system.update((phases[phase]-previous)*item.duration,scene,camera); previous=phases[phase];
            camera.update(1,player,scene.bounds,1280.0f/720);
            HorrorState normal;
            glm::mat4 vp=camera.getProjectionMatrix(1280.0f/720)*camera.getViewMatrix(player,scene.bounds,normal);
            for(unsigned int i=0;i<scene.objects.size();i++) {
                const auto& part=scene.objects[i];
                if(part.id.find(prefix)!=0 || !part.model)continue;
                glm::mat4 matrix=vp*part.getFinalModelMatrix();
                for(unsigned int mesh=0;mesh<part.model->m_meshes.size();mesh++) {
                    const auto& vertices=part.model->m_meshes[mesh].m_vertices;
                    for(unsigned int vertex=0;vertex<vertices.size();vertex++) {
                        glm::vec4 p=matrix*glm::vec4(vertices[vertex].position,1); p/=p.w;
                        if(std::abs(p.x)>=1 || std::abs(p.y)>=1) {
                            throw std::runtime_error("Focus clips "+part.id+" at phase "+std::to_string(phases[phase]));
                        }
                    }
                }
            }
            require(true,"animated assembly stays inside focus view");
            if(hall) {
                glm::vec4 eye=vp*glm::vec4(player.getEyePosition(),1); eye/=eye.w;
                if(std::abs(eye.x)>=1 || std::abs(eye.y)>=1) throw std::runtime_error("Spectator is outside focus view for "+object.id);
                require(true,"watching visitor remains in focus frame");
            }
        }
        system.cancelActiveInteraction(scene,camera);
    }
    if(scene.findObjectIndex("s1_popcorn_lid")>=0) {
        player.resetToSpawn({-6.2f,0,2.43f},-136);
        Camera camera; camera.update(0,player,scene.bounds,1280.0f/720);
        InteractionSystem system;
        require(system.tryInteract(scene,player,camera),"popcorn obscuring approach triggers");
        camera.update(1,player,scene.bounds,1280.0f/720); HorrorState normal;
        require(camera.getPosition(player,scene.bounds,normal).x < -7.6f,"popcorn uses opposite side when visitor hides kettle");
        system.cancelActiveInteraction(scene,camera);
    }
}
void checkScene2CloseViews(Scene& scene, Player& player, Shader& shader) {
    std::vector<CollisionBox> boxes = Collision::getWorldBoxes(
        Scene2Builder::buildCollisionBoxes(scene), scene.objects);
    int tested = 0;
    for (unsigned int index = 0; index < scene.interactables.size(); index++) {
        const Interactable& item = scene.interactables[index];
        const SceneObject& object = scene.objects[item.objectIndex];
        glm::vec3 target = object.baseTransform.position + item.targetOffset;
        int approaches = 0;
        for (int direction = 0; direction < 8; direction++) {
            float angle = glm::radians(direction * 45.0f);
            glm::vec3 position;
            bool found = false;
            for (float distance = 0.5f; distance < 3.0f; distance += 0.05f) {
                position = target + glm::vec3(std::cos(angle), 0, std::sin(angle)) * distance;
                position.y = 0;
                if (!Collision::isBlocked(position, 0.45f, boxes)) { found = true; break; }
            }
            if (!found) continue;
            float yaw = glm::degrees(std::atan2(target.z-position.z, target.x-position.x));
            player.resetToSpawn(position, yaw);
            Camera camera;
            camera.setViewMode(CameraMode::FirstPerson);
            settle(camera, player, scene.bounds);
            InteractionSystem system;
            require(system.tryInteract(scene, player, camera), "close Scene 2 approach triggers");
            require(system.getActiveInteractableIndex() == index, "close test selects intended object");
            float previous = 0;
            float phases[] = {0.2f, 0.6f, 0.85f};
            for (int phase = 0; phase < 3; phase++) {
                system.update((phases[phase]-previous)*item.duration, scene, camera);
                previous = phases[phase];
                settle(camera, player, scene.bounds);
                HorrorState normal;
                glm::mat4 view = camera.getViewMatrix(player, scene.bounds, normal);
                glm::mat4 projection = camera.getProjectionMatrix(16.0f/9.0f);
                for (float height : {0.05f, 1.82f}) {
                    glm::vec4 point = projection * view * glm::vec4(position+glm::vec3(0,height,0),1);
                    point /= point.w;
                    require(std::abs(point.x)<0.98f && std::abs(point.y)<0.98f, "whole spectator fits close Scene 2 view");
                }
                glViewport(0,0,1280,720); glEnable(GL_DEPTH_TEST);
                shader.use(); shader.setMat4("uView",view); shader.setMat4("uProjection",projection);
                shader.setVec3("uViewPos",camera.getPosition(player,scene.bounds,normal));
                LightManager lights; lights.applyToShader(shader,scene,normal);
                GLuint samples[2]; glGenQueries(2,samples);
                GLuint count[2] = {};
                for (int withPlayer = 0; withPlayer < 2; withPlayer++) {
                    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
                    if (withPlayer) player.render(shader,false);
                    shader.setMat4("uModel",object.getFinalModelMatrix());
                    shader.setVec3("uColorTint",object.colorTint);
                    glBeginQuery(GL_SAMPLES_PASSED,samples[withPlayer]);
                    object.model->draw(shader);
                    glEndQuery(GL_SAMPLES_PASSED);
                    glGetQueryObjectuiv(samples[withPlayer],GL_QUERY_RESULT,&count[withPlayer]);
                }
                glDeleteQueries(2,samples);
                if (count[0]<50 || count[1]<count[0]*0.90f) {
                    throw std::runtime_error("Visitor obscures "+object.id+" approach "+std::to_string(direction)+
                        " visible ratio "+std::to_string(float(count[1])/std::max(1u,count[0])));
                }
                require(true,"visitor hides less than ten percent of animated model");
                if (direction == 2 && phase == 1) {
                    glClearColor(.11f,.14f,.18f,1); glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
                    for (const SceneObject& part : scene.objects) if (part.model) {
                        shader.setMat4("uModel",part.getFinalModelMatrix()); shader.setVec3("uColorTint",part.colorTint);
                        part.model->draw(shader);
                    }
                    player.render(shader,false);
                    capture(object.id+"-close",1280,720);
                }
            }
            require(near(position,player.getPosition()) && player.getYawDeg()==yaw, "spectator camera never moves or turns player");
            system.cancelActiveInteraction(scene,camera); settle(camera,player,scene.bounds);
            require(camera.isFirstPerson(),"close view cancellation restores navigation");
            approaches++; tested++;
        }
        require(approaches>=4,"close views cover multiple sides of every Scene 2 interaction");
    }
    require(glGetError()==GL_NO_ERROR,"Scene 2 close-view rendering has no OpenGL errors");
    std::cout << "Scene 2 close approaches checked: " << tested << '\n';
}
void runChecks() {
    std::filesystem::create_directories("build/member2-review");
    const SceneBounds bounds{-8,8,-8,8};
    HorrorState horror;
    InputManager input;
    for (int fps : {30,60,144}) {
        Player p;
        p.resetToSpawn({0,0,0},-90);
        input = InputManager{}; input.m_currentKeys[GLFW_KEY_W]=true;
        for(int i=0;i<fps;++i) p.update(input,1.0f/fps,bounds,false);
        require(near(p.getPosition(),{0,0,-5}),"time-based forward speed");
        p.resetToSpawn({0,0,0},-90); input.m_currentKeys[GLFW_KEY_D]=true;
        for(int i=0;i<fps;++i) p.update(input,1.0f/fps,bounds,false);
        require(std::abs(glm::length(p.getPosition())-5)<0.002f,"diagonal speed normalization");
        p.resetToSpawn({0,0,0},-90); input=InputManager{}; input.m_currentKeys[GLFW_KEY_RIGHT]=true;
        for(int i=0;i<fps;++i) p.update(input,1.0f/fps,bounds,false);
        require(std::abs(p.getYawDeg()-5)<0.002f,"time-based arrow turning");
    }
    Player player; require(player.loadCharacter(),"existing textured character loads");
    input=InputManager{}; input.m_currentKeys[GLFW_KEY_W]=true;
    for(float yaw : {-90.0f,0.0f,90.0f,180.0f}) {
        player.resetToSpawn({0,0,0},yaw);
        for(int i=0;i<200;++i) player.update(input,0.02f,bounds,false);
        const auto pos=player.getPosition();
        require(std::abs(pos.x)<=7.551f && std::abs(pos.z)<=7.551f,"character stays within all boundaries");
        require(!player.update(input,0.02f,bounds,false),"boundary sound fires on edge only");
    }
    auto lockedPos=player.getPosition(); player.update(input,1,bounds,true);
    require(near(lockedPos,player.getPosition()),"interaction locks player");
    player.resetToSpawn({0,0,5},-90);
    Camera camera; camera.update(0,player,bounds,16.0f/9.0f);
    const CameraMode modes[]={CameraMode::FirstPerson,CameraMode::ThirdPerson,CameraMode::Top,CameraMode::Front,CameraMode::Side};
    for(auto mode:modes) {
        camera.setViewMode(mode); settle(camera,player,bounds);
        for(int fps : {30,60,144}) {
            const auto start=camera.getPosition(player,bounds,horror);
            camera.enterFocusMode({2,3,1},{0,1,-4});
            require(near(start,camera.getPosition(player,bounds,horror)),"focus transition starts without a jump");
            camera.setViewMode(CameraMode::Top);
            require(camera.isInFocusMode(),"view keys cannot override interaction focus");
            camera.update(0.1f,player,bounds,16.0f/9.0f);
            require(!near(camera.getPosition(player,bounds,horror),start),"focus camera moves during transition");
            for(int i=0;i<fps;++i) camera.update(1.0f/fps,player,bounds,16.0f/9.0f);
            require(near(camera.getPosition(player,bounds,horror),{2,3,1}),"focus reaches exact requested position");
            camera.exitFocusMode(); settle(camera,player,bounds);
            require(camera.getMode()==mode,"returns to previous camera mode");
            require(near(camera.getPosition(player,bounds,horror),start),"returns to previous camera position");
        }
    }
    for(float aspect:{16.0f/9.0f,1.0f,0.5625f,3.0f}) {
        for(auto mode:{CameraMode::Top,CameraMode::Front,CameraMode::Side}) {
            camera.setViewMode(mode); settle(camera,player,bounds,aspect);
            auto vp=camera.getProjectionMatrix(aspect)*camera.getViewMatrix(player,bounds,horror);
            for(float x:{-10.0f,10.0f}) for(float y:{0.0f,7.0f}) for(float z:{-10.0f,10.0f}) {
                auto q=vp*glm::vec4(x,y,z,1); q/=q.w;
                require(std::abs(q.x)<1 && std::abs(q.y)<1 && std::abs(q.z)<1,"overview frames whole room at every aspect ratio");
            }
            require(!camera.shouldRenderObject("s1_ceiling"),"overview removes opaque ceiling");
            require(!camera.shouldRenderObject("s1_hall_walls"),"overview removes current hall walls");
            require(!camera.shouldRenderObject("s1_hall_wall_panels"),"overview removes hall wall panels");
            require(!camera.shouldRenderObject("s1_hall_columns_beams"),"overview removes overhead beams");
            require(!camera.shouldRenderObject("s1_hall_ceiling_lights"),"overview removes current ceiling lights");
            require(camera.shouldRenderObject("s1_ferris_wheel"),"overview retains rides");
        }
    }
    camera.setViewMode(CameraMode::FirstPerson); settle(camera,player,bounds);
    require(camera.shouldRenderObject("s1_ceiling"),"navigation restores room shell");
    require(camera.shouldRenderObject("s1_hall_walls"),"navigation restores current hall walls");
    horror.cameraShakeOffset={0.1f,0.2f,-0.1f};
    require(near(camera.getPosition(player,bounds,horror),player.getEyePosition()+horror.cameraShakeOffset),"M3 shake is applied without accumulation");
    horror={};
    UIManager ui; ui.initialize();
    input=InputManager{};
    for(int key=0;key<4;++key) {
        input.m_currentKeys.fill(false); input.m_currentKeys[GLFW_KEY_1+key]=true;
        require(ui.update(input,camera),"all four UI shortcuts work");
    }
    require(camera.getMode()==CameraMode::FirstPerson,"overview returns to preferred perspective");
    input.m_currentKeys.fill(false); input.m_currentKeys[GLFW_KEY_4]=true;
    require(ui.update(input,camera) && camera.getMode()==CameraMode::ThirdPerson,"perspective toggles first/third");
    for(int width:{1280,600}) {
        input=InputManager{}; input.m_width=width;
        const int columns=width<760?2:4;
        const float w=std::min(190.0f,(width-32.0f-(columns-1)*8.0f)/columns);
        for(int i=0;i<4;++i) {
            input.m_mouseX=24+(i%columns)*(w+8); input.m_mouseY=30+(i/columns)*52;
            input.m_mouseDown=true; input.m_previousMouseDown=false;
            ui.update(input,camera);
            const auto expected=i==0?CameraMode::Top:i==1?CameraMode::Front:i==2?CameraMode::Side:CameraMode::ThirdPerson;
            require(camera.getMode()==expected,"mouse button hit testing at wide/narrow sizes");
        }
    }
    camera.enterFocusMode({1,2,3},{0,1,0});
    require(!ui.update(input,camera),"UI ignores clicks while interacting");
    AudioManager audio;
    const int audioKeys[] = {GLFW_KEY_MINUS,GLFW_KEY_EQUAL,GLFW_KEY_KP_SUBTRACT,GLFW_KEY_KP_ADD};
    for (int i=0;i<4;i++) {
        input=InputManager{}; input.m_currentKeys[audioKeys[i]]=true;
        ui.updateAudio(input,audio);
        float expected = i%2==0 ? 0.9f : 1.0f;
        require(std::abs(audio.getVolume()-expected)<0.001f,"keyboard volume changes by ten percent during focus");
        input.m_previousKeys=input.m_currentKeys;
        ui.updateAudio(input,audio);
        require(std::abs(audio.getVolume()-expected)<0.001f,"held volume key does not change every frame");
    }
    input=InputManager{}; input.m_currentKeys[GLFW_KEY_M]=true;
    ui.updateAudio(input,audio);
    require(audio.isMuted() && camera.isInFocusMode(),"M mutes without interrupting interaction camera");
    input.m_previousKeys=input.m_currentKeys; ui.updateAudio(input,audio);
    require(audio.isMuted(),"holding M does not repeatedly toggle mute");
    for (int width : {1280,600}) {
        audio.setMuted(false); audio.setVolume(1.0f);
        for (int button=0;button<3;button++) {
            input=InputManager{}; input.m_width=width; input.m_height=720;
            const float offsets[]={28,88,230};
            input.m_mouseX=width-340+offsets[button]; input.m_mouseY=648;
            input.m_mouseDown=true; ui.updateAudio(input,audio);
            if (button==0) require(std::abs(audio.getVolume()-0.9f)<0.001f,"click volume down at wide/narrow sizes");
            if (button==1) require(std::abs(audio.getVolume()-1.0f)<0.001f,"click volume up at wide/narrow sizes");
            if (button==2) require(audio.isMuted(),"click mute at wide/narrow sizes");
        }
    }
    camera.resetForScene(); player.resetToSpawn({0,0,6},-90); settle(camera,player,bounds);
    require(!camera.isInFocusMode() && !camera.isTransitioning(),"scene reset clears focus and transition");
    Shader shader; require(shader.loadFromFiles("shaders/lit.vert","shaders/lit.frag"),"lighting shader loads");
    std::array<Scene,2> scenes={Scene1Builder::build(),Scene2Builder::build()};
    require(scenes[0].findObjectIndex("s1_bumper_cars")>=0 && scenes[0].findObjectIndex("s1_bumper_car")>=0,
        "static bumper-car models remain in scene");
    require(scenes[0].interactables.size()==6,"six Scene 1 interactions remain after car removal");
    for (const Interactable& item : scenes[0].interactables) {
        require(scenes[0].objects[item.objectIndex].id!="s1_bumper_car","car is not registered as an interaction target");
    }
    LightManager lights;
    for(int sceneIndex=0;sceneIndex<2;++sceneIndex) {
        Scene& scene=scenes[sceneIndex];
        checkInteractionFraming(scene,player);
        if (sceneIndex == 1) checkScene2CloseViews(scene,player,shader);
        player.resetToSpawn(scene.playerSpawn,scene.playerYawDeg);
        for(auto mode:modes) {
            camera.setViewMode(mode); settle(camera,player,scene.bounds);
            glViewport(0,0,1280,720); glEnable(GL_DEPTH_TEST); glClearColor(0.11f,0.14f,0.18f,1);
            glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
            shader.use(); shader.setMat4("uView",camera.getViewMatrix(player,scene.bounds,horror));
            shader.setMat4("uProjection",camera.getProjectionMatrix(16.0f/9.0f));
            shader.setVec3("uViewPos",camera.getPosition(player,scene.bounds,horror));
            lights.applyToShader(shader,scene,horror);
            for(const auto& object:scene.objects) if(object.model && camera.shouldRenderObject(object.id)) {
                shader.setMat4("uModel",object.getFinalModelMatrix()); shader.setVec3("uColorTint",object.colorTint);
                object.model->draw(shader);
            }
            player.render(shader,camera.isFirstPerson());
            ui.render(1280,720,mode,false,false);
            GLint program; glGetIntegerv(GL_CURRENT_PROGRAM,&program);
            require(program==static_cast<GLint>(shader.getProgramID()) && glIsEnabled(GL_DEPTH_TEST),"UI restores scene rendering state");
            require(glGetError()==GL_NO_ERROR,"render completes without OpenGL errors");
            capture("scene"+std::to_string(sceneIndex+1)+"-view"+std::to_string(static_cast<int>(mode)),1280,720);
        }

        for(auto mode:modes) {
            player.resetToSpawn(sceneIndex==0?glm::vec3(-0.84f,0,-5.8f):glm::vec3(0,0,-2.5f),-90);
            camera.setViewMode(mode); settle(camera,player,scene.bounds);
            InteractionSystem interactions;
            require(interactions.tryInteract(scene,player,camera),"real scene interaction triggers");
            camera.update(0.2f,player,scene.bounds,16.0f/9.0f);
            interactions.cancelActiveInteraction(scene,camera);
            require(camera.getMode()==mode,"Member 4 cancellation restores previous view");
        }
        for(int fps : {30,60,144}) {
            player.resetToSpawn(sceneIndex==0?glm::vec3(-0.84f,0,-5.8f):glm::vec3(0,0,-2.5f),-90);
            camera.setViewMode(CameraMode::FirstPerson); settle(camera,player,scene.bounds);
            InteractionSystem interactions;
            require(interactions.tryInteract(scene,player,camera),"completion test starts real interaction");
            for(int frame=0;frame<8*fps;++frame) {
                interactions.update(1.0f/fps,scene,camera);
                camera.update(1.0f/fps,player,scene.bounds,16.0f/9.0f);
            }
            require(!interactions.isInteracting() && camera.isFirstPerson() && !camera.isTransitioning(),
                    "real interaction completes and smoothly returns at 30/60/144 FPS");
            for(const auto& object:scene.objects) {
                require(near(object.interactionOffset.position,glm::vec3(0)) &&
                        near(object.interactionOffset.rotationDeg,glm::vec3(0)) &&
                        near(object.interactionOffset.scale,glm::vec3(1)),"interaction transforms reset after completion");
            }
        }
    }
    glViewport(0,0,600,720); glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    ui.render(600,720,CameraMode::Top,true,true); capture("ui-narrow",600,720);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    ui.render(600,720,CameraMode::InteractionFocus,false,false,0.4f,true); capture("ui-focus",600,720);

    const SceneBounds walkBounds{-100,100,-100,100};
    for(int fps:{30,60,144}) {
        player.resetToSpawn({0,0,0},90);
        input=InputManager{}; input.m_currentKeys[GLFW_KEY_W]=true;
        for(int frame=0;frame<fps;++frame) player.update(input,1.0f/fps,walkBounds,false);
        const float expectedPhase=std::fmod(5.0f*6.2831853f/2.2f,6.2831853f);
        require(std::abs(player.m_walkPhase-expectedPhase)<0.001f,"walk cycle is distance based at 30/60/144 FPS");
        require(player.m_walkWeight>0.99f,"walking blends in");
        input.m_currentKeys.fill(false);
        for(int frame=0;frame<fps;++frame) player.update(input,1.0f/fps,walkBounds,false);
        require(player.m_walkWeight==0 && player.m_walkPhase==0,"release settles into neutral stance");
        input.m_currentKeys[GLFW_KEY_W]=true;
        player.update(input,.1f,walkBounds,false);
        for(int frame=0;frame<fps;++frame) player.update(input,1.0f/fps,walkBounds,true);
        require(player.m_walkWeight==0,"interaction lock settles walking");
    }
    for(int key:{GLFW_KEY_W,GLFW_KEY_S,GLFW_KEY_A,GLFW_KEY_D}) {
        player.resetToSpawn({0,0,0},-90); input=InputManager{};
        input.m_currentKeys[key]=true;
        for(int frame=0;frame<240;++frame) player.update(input,1.0f/60,bounds,false);
        require(player.m_walkWeight==0,"holding movement against a boundary does not walk in place");
    }
    player.resetToSpawn({0,0,0},90);
    require(player.m_walkWeight==0 && player.m_walkPhase==0,"scene spawn resets gait");
    auto floor=Model::createGroundPlane(8,8,{102,118,126},{94,110,118});
    const auto renderCharacter=[&](const std::string& name,glm::vec3 offset) {
        glViewport(0,0,720,720); glEnable(GL_DEPTH_TEST);
        glClearColor(.14f,.18f,.23f,1); glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        const glm::vec3 pos=player.getPosition();
        shader.use();
        shader.setMat4("uView",glm::lookAt(pos+offset,pos+glm::vec3(0,.95f,0),glm::vec3(0,1,0)));
        shader.setMat4("uProjection",glm::perspective(glm::radians(40.0f),1.0f,.1f,30.0f));
        shader.setVec3("uViewPos",pos+offset);
        shader.setVec3("uAmbientColor",glm::vec3(1)); shader.setFloat("uAmbientStrength",.55f);
        shader.setBool("uDirLight.enabled",true); shader.setVec3("uDirLight.direction",glm::vec3(-.4f,-1,-.6f));
        shader.setVec3("uDirLight.color",glm::vec3(1)); shader.setFloat("uDirLight.intensity",.65f);
        shader.setBool("uPointLight.enabled",false); shader.setBool("uSpotLight.enabled",false);
        shader.setMat4("uModel",glm::translate(glm::mat4(1),pos)); shader.setVec3("uColorTint",glm::vec3(1));
        floor->draw(shader); player.render(shader,false);
        require(glGetError()==GL_NO_ERROR,"animated character renders cleanly");
        capture(name,720,720);
    };
    renderCharacter("visitor-front",{.5f,1.5f,3.6f});
    renderCharacter("visitor-back",{-.5f,1.5f,-3.6f});
    renderCharacter("visitor-side",{3.6f,1.5f,.2f});
    input=InputManager{}; input.m_currentKeys[GLFW_KEY_W]=true;
    for(int frame=0;frame<60;++frame) {
        player.update(input,1.0f/60,walkBounds,false);
        if(frame%3==0) renderCharacter("visitor-walk-"+std::to_string(frame),{2.5f,1.7f,3.0f});
    }
    ui.shutdown();
    require(glGetError()==GL_NO_ERROR,"UI cleanup has no OpenGL errors");
    std::cout << "PASS: " << checks << " Member 2 checks\n";
}
int main() {
    if(!glfwInit()) return 2;
    glfwWindowHint(GLFW_VISIBLE,GLFW_FALSE);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3); glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window=glfwCreateWindow(1280,720,"Member 2 checks",nullptr,nullptr);
    if(!window) { glfwTerminate(); return 2; }
    glfwMakeContextCurrent(window);
    if(!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) return 2;
    int result=0;
    try { runChecks(); } catch(const std::exception& e) { std::cerr << "FAIL: " << e.what() << '\n'; result=1; }
    glfwDestroyWindow(window); glfwTerminate();
    return result;
}
