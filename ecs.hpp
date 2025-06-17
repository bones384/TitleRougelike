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

class Entity;

using entity_id_type = typename std::uint16_t;

class ActorComponent;

template<typename T>
constexpr size_t type_hash() {

    return std::hash<std::string_view>{}(std::string_view(__PRETTY_FUNCTION__));

}


class Registry {


    using ComponentStorage = std::unordered_map<size_t , std::shared_ptr<void>>;
    std::shared_ptr<ComponentStorage> componentStorage;
    entity_id_type entity_count = 0;

public:

    class System {

    protected:
        Registry *reg;
    public:
        virtual void update() = 0;

        System(Registry *ptr);

        static void init() {};

        static System *getInstance() { return nullptr; };
    };

    std::vector<System *> systems;

    template<typename TComponent>
    [[nodiscard]] std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> GetComponentDataArray();

    [[nodiscard]] std::shared_ptr<Entity> AddEntity();

    template<typename TSystemType, typename... Args>
    requires std::derived_from<TSystemType, System>
    void AddSystem(Args ...args) {
        TSystemType::init(this, args...);
        systems.push_back(TSystemType::getInstance());
    }

    sparse_vector<std::shared_ptr<Entity>> entities;


    template<typename TComponent, typename... ComponentArgs>
    requires std::derived_from<TComponent, Component>
    void Add(entity_id_type &entityId, ComponentArgs ...args);

    template<typename TComponent, typename... ComponentArgs>
    requires std::derived_from<TComponent, Component>
    void Add(const std::shared_ptr<Entity> &entity, ComponentArgs ...args);
Registry()
{
componentStorage = std::make_shared<ComponentStorage>();
}

};


template<typename TComponent>
std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> Registry::GetComponentDataArray() {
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

    std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> a = GetComponentDataArray<TComponent>();

    a->push_back(entityId, std::make_shared<TComponent>(entityId, args...));

}

template<typename TComponent, typename... ComponentArgs>
requires std::derived_from<TComponent, Component>
void Registry::Add(const std::shared_ptr<Entity> &entity, ComponentArgs ...args) {

    std::shared_ptr< sparse_vector<std::shared_ptr<TComponent>>> a = GetComponentDataArray<TComponent>();

    a->push_back(entity->id, std::make_shared<TComponent>(entity->id, args...));

}
