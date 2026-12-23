/**
 * @file Sights.h
 * @brief What the landmarks do (the "act" lines of their enemy entries, docs/DATA.md): steam and burn, blink, sweep a
 *        beam round, send out rings, throw sparks and arcs, launch their rocket as the pilots pass. Only to be seen;
 *        the World knows nothing of it.
 * @author Rene Weller
 */
#pragma once

#include "Deep.h"
#include "Forge.h"
#include "Sim.h"
#include "Terrain.h"

#include <raylib.h>

#include <functional>

namespace zenith
{

/** @brief The landmarks' acts. */
class Sights
{
public:
    /** @brief Draws a model standing in the landscape: the model, its place in the world, its foot's height. */
    using DrawFn = std::function<void( const ModelMesh &, const Matrix &, float )>;

    /**
     * @brief Moves the clock on: steam, smoke and fire rise (once a frame).
     * @param[in]     w     the field
     * @param[in]     land  the ground
     * @param[in,out] fx    takes them
     */
    void update( const World &w, const Terrain &land, DeepFx &fx );

    /**
     * @brief The frame's lights, and what flies off (inside BeginMode3D, after the ground).
     * @param[in]     w      the field
     * @param[in]     land   the ground
     * @param[in]     forge  the models
     * @param[in]     time   seconds
     * @param[in]     show   draws a model
     * @param[in,out] fx     takes the lights
     */
    void draw( const World &w, const Terrain &land, Forge &forge, float time, const DrawFn &show, DeepFx &fx );

private:
    float m_last = 0.0f;   ///< the clock at the last update
};

}   // namespace zenith
