//
// Created by mkowa on 01.06.2025.
//

#pragma once

#include <functional>
#include <memory>
#include <typeindex>
#include "sparse.hpp"
#include "vector.hpp"
#include "entity.hpp"
#include "level.hpp"

class Entity;

using entity_id_type = typename std::uint16_t;

class ActorComponent;

template<typename T>
constexpr size_t type_hash() {

    return std::hash<std::string_view>{}(std::string_view(__PRETTY_FUNCTION__));

}


class Registry {


    using ComponentStorage = std::unordered_map<size_t, std::shared_ptr<void>>;
    std::shared_ptr<ComponentStorage> componentStorage;
    static entity_id_type entity_count;

    Registry() {
        componentStorage = std::make_shared<ComponentStorage>();
    }

    static Registry *instance;

public:
    Registry(Registry &other) = delete;

    class System {

    protected:
        Registry *reg;
    public:
        virtual void update() = 0;

        virtual void removeEntity(entity_id_type &id) = 0;

        System(Registry *ptr);

        static void init() {};

        virtual void clear() = 0;

        static System *getInstance() { return nullptr; };
    };

    static std::vector<System *> systems;

    template<typename TComponent>
    [[nodiscard]] std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> getComponentDataArray();

    [[nodiscard]] std::shared_ptr<Entity> AddEntity();

    void removeEntity(entity_id_type &ide) {
        std::cout << "Removing entity " << ide << '\n';
        for (auto &x: systems) {
            x->removeEntity(ide);
        }
        auto ent = entities.ifContainsGet(ide);
        if(ent.has_value()) {
            Level::getInstance()->at(ent.value()->position)->entities_on_tile.ifContainsRemove(ide);
            Level::getInstance()->at(ent.value()->position)->blocks_walking= false; }
        entities.ifContainsRemove(ide);
    }

    template<typename TSystemType, typename... Args>
    requires std::derived_from<TSystemType, System>
    void AddSystem(Args ...args) {
        TSystemType::init(this, args...);
        systems.push_back(TSystemType::getInstance());
    }

    static sparse_vector<std::shared_ptr<Entity>> entities;


    template<typename TComponent, typename... ComponentArgs>
    requires std::derived_from<TComponent, Component>
    void Add(entity_id_type &entityId, ComponentArgs ...args);

    template<typename TComponent, typename... ComponentArgs>
    requires std::derived_from<TComponent, Component>
    Registry *Add(const std::shared_ptr<Entity> &entity, ComponentArgs ...args);

    static Registry *getInstance();

    static void clearEntities() {
        for (auto &s: systems) {
            s->clear();
        }
        entities.clear();
        entity_count = 0;
    }
};


template<typename TComponent>
std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> Registry::getComponentDataArray() {
    size_t typeID = type_hash<TComponent>();
    auto it = componentStorage->find(typeID);

    if (it == componentStorage->end()) {
        // Create and store new component data array
        auto data = std::make_shared<sparse_vector<std::shared_ptr<TComponent>>>();
        (*componentStorage)[typeID] = data;
        return data;
    }

    // Cast back to correct type
    return std::static_pointer_cast<sparse_vector<std::shared_ptr<TComponent>>>(it->second);
}

template<typename TComponent, typename... ComponentArgs>
requires std::derived_from<TComponent, Component>
void Registry::Add(entity_id_type &entityId, ComponentArgs ...args) {

    std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> a = getComponentDataArray<TComponent>();

    a->push_back(entityId, std::make_shared<TComponent>(entityId, args...));

}

template<typename TComponent, typename... ComponentArgs>
requires std::derived_from<TComponent, Component>
Registry *Registry::Add(const std::shared_ptr<Entity> &entity, ComponentArgs ...args) {

    std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> a = getComponentDataArray<TComponent>();

    a->push_back(entity->id, std::make_shared<TComponent>(entity->id, args...));
    return instance;
}

