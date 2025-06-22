//
// Created by mkowa on 01.06.2025.
//

#pragma once

#include <functional>
#include <memory>
#include <concepts>
#include <typeindex>
#include "sparse.hpp"
#include "vector.hpp"
#include "entity.hpp"
#include "level.hpp"

using entity_id_type = typename std::uint16_t;

/*(i)when type_hash<T> is called it returns the output of std::hash
for the output of __PRETTY_FUNCTION__, which is unique per type, but always equal for the same type.
as such, it's made a constexpr, and a call to, say, map[type_hash<int>()] is replaced during
compilation to map[(some value)].
 */
template<typename T>
constexpr size_t type_hash() {

    return std::hash<std::string_view>{}(std::string_view(__PRETTY_FUNCTION__));

}

template<typename T>
concept component = std::derived_from<T, Component>;

class System;

template<typename T>
concept system_concept = std::derived_from<T, System>; //! "system" is reserved internally :(
class Registry {


    using ComponentStorage = std::unordered_map<size_t, std::shared_ptr<void>>;
    //(i) Shared pointer to void: like *(void) can be used as a generic pointer to 'any' data (I think)

    std::shared_ptr<ComponentStorage> componentStorage;
    static entity_id_type entity_count;

    Registry() {
        componentStorage = std::make_shared<ComponentStorage>();
    }

    static Registry *instance;

public:
    Registry(Registry &other) = delete;

    class System {

    public:
        virtual void update() = 0;

        virtual void removeEntity(entity_id_type &id) = 0;

        System() = default;

        static void init() {};

        virtual void clear() = 0;

        static System *getInstance() { return nullptr; };
    };

    static std::vector<System *> systems;

    template<component TComponent>
    [[nodiscard]] std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> getComponentDataArray();

    [[nodiscard]] std::shared_ptr<Entity> AddEntity();

    void removeEntity(entity_id_type &ide) {
        std::cout << "Removing entity " << ide << '\n';
        for (auto &x: systems) {
            x->removeEntity(ide);
        }
        auto ent = entities.ifContainsGet(ide);
        if (ent.has_value()) {
            Level::getInstance()->at(ent.value()->position)->entities_on_tile.ifContainsRemove(ide);
            Level::getInstance()->at(ent.value()->position)->blocks_walking = false;
        }
        entities.ifContainsRemove(ide);
    }

    template<typename TSystemType, typename... Args>
    requires std::derived_from<TSystemType, System>
    void AddSystem(Args ...args) {
        TSystemType::init(this, args...);
        systems.push_back(TSystemType::getInstance());
    }

    static sparse_vector<std::shared_ptr<Entity>> entities;


    template<component TComponent, typename... ComponentArgs>
    void Add(entity_id_type &entityId, ComponentArgs ...args);

    template<component TComponent, typename... ComponentArgs>
    Registry *Add(const std::shared_ptr<Entity> &entity, ComponentArgs ...args);

    static Registry *getInstance();

    static void clearEntities() {
        for (auto &s: systems) {
            s->clear();
        }
        entities.clear();
        entity_count = 0;
    }

    static void clearSystems() {
        systems.clear();
    }
};


template<component TComponent>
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

template<component TComponent, typename... ComponentArgs>
void Registry::Add(entity_id_type &entityId, ComponentArgs ...args) {

    std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> a = getComponentDataArray<TComponent>();

    a->push_back(entityId, std::make_shared<TComponent>(entityId, args...));

}

template<component TComponent, typename... ComponentArgs>
Registry *Registry::Add(const std::shared_ptr<Entity> &entity, ComponentArgs ...args) {

    std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> a = getComponentDataArray<TComponent>();

    a->push_back(entity->id, std::make_shared<TComponent>(entity->id, args...));
    return instance;
}

