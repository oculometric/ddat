#include <hop_engine.h>

#include "MTVT.h"
#include "demo_functions.h"

using namespace HopEngine;

class MyGame : public Application
{
private:
    WeakRef<CameraComponent> camera;
    WeakRef<StaticMeshComponent> mesh;

public:
    void awake() override
    {
        // load the package containing our resources
        Package::importPackage("resources.hop");

        // update the window title and icon
        RenderServer::setTitle("MTVT - cassette's FYP");
        RenderServer::setIcon("res://icon2.png");

        // create a scene and make it current
        auto scene = Scene::create("scene");
        Engine::setScene(scene);

        // add a camera
        camera = scene->addObject<CameraComponent>("camera");
        camera->getTransform().lookAt(glm::vec3{ 2, 2, 2 }, glm::vec3{ 0, 0, 0 }, glm::vec3{ 0, 0, 1 });

        mesh = scene->addObject<StaticMeshComponent>("mesh");
        mesh->material = Engine::loadMaterial("res://material.hmat");
        MTVT::Builder builder;
        builder.configure({ -1, -1, -1 }, { 1, 1, 1 }, 0.1f, fbmFunc, 0.0f);
        builder.configureModes(MTVT::Builder::BODY_CENTERED_DIAMOND, MTVT::Builder::INTEGRATED, 12);
        MTVT::DebugStats stats;
        auto m = builder.generate(stats);
        std::vector<Mesh::Vertex> verts;
        std::vector<uint16_t> inds;
        for (size_t i = 0; i < m.vertices.size(); ++i)
            verts.push_back({ glm::vec4(m.vertices[i], 0), {}, glm::vec4(m.normals[i], 0), {}, {} });
        for (const auto& ind : m.indices)
            inds.push_back(ind);
        mesh->mesh = new Mesh(verts, inds);
    }

    void update(float delta_time) override
    {
        Engine::debugCamera(camera->getOwner());

        MTVT::Builder builder;
        builder.configure({ -1, -1, -1 }, { 1, 1, 1 }, 0.1f, asteroidFunc, 0.0f);
        builder.configureModes(MTVT::Builder::BODY_CENTERED_DIAMOND, MTVT::Builder::INTEGRATED, 12);
        MTVT::DebugStats stats;
        auto m = builder.generate(stats);
        std::vector<Mesh::Vertex> verts;
        std::vector<uint16_t> inds;
        for (size_t i = 0; i < m.vertices.size(); ++i)
            verts.push_back({ glm::vec4(m.vertices[i], 0), {}, glm::vec4(m.normals[i], 0), {}, {} });
        for (const auto& ind : m.indices)
            inds.push_back(ind);
        mesh->mesh = new Mesh(verts, inds);
    }
};

int main()
{
    Engine::init(Engine::InitParams{ false, Debug::DEBUG_INFO, false });
    Engine::startApplication<MyGame>();
    Engine::destroy();

    return 0;
}