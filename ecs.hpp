//
// Created by mkowa on 01.06.2025.
//

#pragma once

#include <functional>
#include <memory>
#include "sparse.hpp"
#include "vector.hpp"
#include "entity.hpp"

class Entity;

using entity_id_type = typename std::uint16_t;

template<typename TypeToCheck, typename... TypesToCheckAgainst>
concept TypeIn = (std::same_as<std::remove_cvref_t<TypeToCheck>, TypesToCheckAgainst> || ...);

template<typename... Args>
concept NonVoidArgs = sizeof...(Args) > 0;

class ActorComponent;

class DummyComponent1 {

};

class DummyComponent2 {

};

template<typename ... TComponent>
concept IsBasicType = ((
        not std::is_pointer_v<TComponent> &&
        not std::is_reference_v<TComponent> &&
        not std::is_const_v<TComponent> &&
        not std::is_volatile_v<TComponent>) &&
        ...);


class Registry {


    using ComponentMatrix = std::tuple<
            std::shared_ptr<sparse_vector<std::shared_ptr<ActorComponent>>>
    >;


    std::shared_ptr<ComponentMatrix> regs;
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

    [[nodiscard]] std::shared_ptr<ComponentMatrix> GetComponentMatrix();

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
    regs = std::make_shared<ComponentMatrix>(
            std::make_shared<sparse_vector<std::shared_ptr<ActorComponent>>>()
    );
}

};


template<typename TComponent>
std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>> Registry::GetComponentDataArray() {
    return std::get<std::shared_ptr<sparse_vector<std::shared_ptr<TComponent>>>>(*regs);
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
// Multiple components

//a component
