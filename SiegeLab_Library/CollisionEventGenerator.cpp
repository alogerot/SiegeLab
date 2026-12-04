#include "CollisionEventGenerator.h"

void CollisionEventGenerator::Generate(std::vector<ContactSnapshot>& snapshots)
{
    bool is_there = false;
    for (ContactSnapshot& snapshot : snapshots)
    {
        is_there = false;
        for(CollisionEvent& event : events)
        {
            if(event == snapshot)
            {
                is_there = true;
            }
        }
        if (!is_there)
            dispatch_events.push_back(CollisionEvent{
                    .phase = Phase::Enter,
                    .entityA = snapshot.entityA,
                    .entityB = snapshot.entityB,
                    .impactSpeed = snapshot.closingSpeed
                });
            events.push_back(CollisionEvent{
                    .phase = Phase::Enter,
                    .entityA = snapshot.entityA,
                    .entityB = snapshot.entityB,
                    .impactSpeed = snapshot.closingSpeed
                });
    }
    for (CollisionEvent& event : events)
    {
        is_there = false;
        for (ContactSnapshot& snapshot : snapshots)
        {
            if (event == snapshot)
            {
                is_there = true;
            }
        }
        if (!is_there)
        {
            if (event.phase == Phase::Exit)
            {
                auto it = std::find_if(events.begin(), events.end(), [event](CollisionEvent& _event) {return event == _event;});
                if(it != events.end())
                {
                    events.erase(it);
                    continue;
                }
            }
            event.phase = Phase::Exit;
            dispatch_events.push_back(CollisionEvent{
                    .phase = Phase::Exit,
                    .entityA = event.entityA,
                    .entityB = event.entityB,
                    .impactSpeed = event.impactSpeed
                });
        }
    }
}

void CollisionEventGenerator::Reset()
{
    dispatch_events.clear();
}

bool CollisionEvent::operator==(ContactSnapshot snapshot)
{
    return ((this->entityA == snapshot.entityA && this->entityB == snapshot.entityB) || (this->entityA == snapshot.entityB && this->entityB == snapshot.entityA)) && this->impactSpeed == snapshot.closingSpeed;
}
bool CollisionEvent::operator==(CollisionEvent other)
{
    return this->entityA == other.entityA && this->entityB == other.entityB && this->impactSpeed == other.impactSpeed;
}
