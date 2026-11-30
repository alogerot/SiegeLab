#include "CollisionEventGenerator.h"

void CollisionEventGenerator::Generate(std::vector<ContactSnapshot>& snapshots)
{
    for (ContactSnapshot& snapshot : snapshots)
    {
        events.push_back(CollisionEvent{
            .phase = Phase::Enter,
            .entityA = snapshot.entityA,
            .entityB = snapshot.entityB,
            .impactSpeed = snapshot.closingSpeed
            });
    }
}

void CollisionEventGenerator::Reset()
{
    events.clear();
}
