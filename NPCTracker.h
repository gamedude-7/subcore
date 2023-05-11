#ifndef INC_NPCTRACKER_H
#define INC_NPCTRACKER_H

#include "Definitions.h"

class NPCTracker
{
public:
	NPCTracker();
	~NPCTracker();

	Vector2D GetPosition();
	Vector2D GetCurrentSegment();
	void LoadPath(SEGMENTLOOP &enemy_path, double enemySpeed);
	void Update(double speed_factor);

private:

	SEGMENTLOOP path;
	Uint16 current_segment;
	double current_segLength;
	double t;
	double speed;
	Vector2D direction;
	Vector2D localPos;
};

#endif /* INC_TRACKER_H */