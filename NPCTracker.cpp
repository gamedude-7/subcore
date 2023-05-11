#include "NPCTracker.h"

NPCTracker::NPCTracker()
{
	speed = 0;
	current_segment = 0;
	current_segLength = 0;
	direction = Vector2D(0, 0);
	t = 0.0;
	speed = 0.0;
}

NPCTracker::~NPCTracker()
{

}

void NPCTracker::LoadPath(SEGMENTLOOP &loop, double enemySpeed)
{
	path = loop;
	speed = enemySpeed;
}

void NPCTracker::Update(double speed_factor)
{
	// speed factor is used to scale things up or down as the framerate wavers
	double distance;

	distance = speed * speed_factor;

	t += distance;

	// if done traversing segment, go to next
	if(t >= current_segLength)
	{
		current_segment++;

		// if we are on last segment, go back to start of path
 		if(current_segment >  (path.size() - 1))
		{
			current_segment = 0;
		}

		Vector2D local_segment = path[current_segment].v2 - path[current_segment].v1;
		current_segLength = local_segment.Length();

		direction = local_segment;
		direction.Normalize();
		
		t = 0.0;
	}
}

Vector2D NPCTracker::GetPosition()
{
	return path[current_segment].v1 + (direction * t);
}

Vector2D NPCTracker::GetCurrentSegment()
{
	return path[current_segment].v2 - path[current_segment].v1;
}