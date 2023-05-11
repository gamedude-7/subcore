#include "submotion.h"
double checklen = 0;
SubMotion::SubMotion()
{
	ZeroValues();
}
SubMotion::SubMotion(FrameCounter *framecounter)
{
	ZeroValues();
	Initialize(framecounter);
}

SubMotion::~SubMotion()
{

}

void SubMotion::ZeroValues()
{
	position = Vector2D(0.0, 0.0);
	
	initialized = false;
}

bool SubMotion::Initialize(FrameCounter *framecounter)
{
	if(framecounter != NULL)
	{
		fcounter = framecounter;
		initialized = true;
	}

	return initialized;
}
Vector2D SubMotion::GetSubPosition()
{
	return position;
}

void SubMotion::SetSubPosition(double x, double y)
{
	position.x = x;
	position.y = y;
}

int SubMotion::GetSubXPosition()
{
	return (int)position.x;
}

int SubMotion::GetSubYPosition()
{
	return (int)position.y;
}

bool SubMotion::SetMap(SubCoreMap *map)
{
	// stop the sub
	sub_velocity = Vector2D(0, 0);

	/* set the selected edgemap to be used for collision detection */
	collider.SetMap(map);

	// store a copy here too so we can fetch the currents from it
	this->map = map;

	/* store the player start position in this class */
	position = map->GetStartPos();
	
	return true;
}

/* http://stackoverflow.com/questions/667034/simple-physics-based-movement */
bool SubMotion::Move(Vector2D direction, bool speed_burst)
{
	bool ret = true;

	/* you must initialized this class before using it! */
	if(initialized)
	{
		//sub's top speed should be 3 pixels per frame
		//sub should take 3 seconds to accelerate to top speed

		double current_radius;

		double top_speed; // pixels per frame
		double sec_to_top_speed;
		double accel; // takes 60 frames( 2 seconds to reach top speed
		//accel *= acceleration_scale;
		double friction;
		double cur_speed;


		current_radius = 200.0;

		if(speed_burst == true)
		{
			top_speed = fcounter->AdjustValue( 6.0 ); // pixels per frame
			sec_to_top_speed = 1.0;
		}
		else
		{
			top_speed = fcounter->AdjustValue( 4.0 ); // pixels per frame
			sec_to_top_speed = 2.0;
		}

		accel = (top_speed / ((double)fcounter->GetFPS() * sec_to_top_speed)); // takes 60 frames( 2 seconds to reach top speed
		friction = accel / (top_speed * top_speed);
		
		cur_speed = (fcounter->AdjustValue(CURRENT_SPEED) / ((double)fcounter->GetFPS() * CURRENT_SEC_TO_TOP_SPEED)); // takes 60 frames( 2 seconds to reach top speed

		// calulate and add trust from sub's engine
		Vector2D thrust = direction;
				 thrust.Normalize();
				 thrust *= accel;

		sub_velocity += thrust;
		//

		// calculate and add force from currents
		for(Uint32 i = 0; i < map->currents.size(); i++)
		{
			Vector2D center = map->currents[i]->GetCenter();
			if(position.Distance(center) < current_radius)
			{
				sub_velocity += map->currents[i]->GetVelocity() * cur_speed;
				// get the current direction
				/*Vector2D current = map->currents[i].v2 - map->currents[i].v1;
						 current.Normalize();
						 current *= cur_speed;
				
				sub_velocity += current;*/
			}
		}
		//

		//decay the sub's velocity
		double length = sub_velocity.Length();
		//if(length > checklen) checklen = length;
		double f = friction * (length * length);
		//if(f > checklen) checklen = f;

		Vector2D decay = sub_velocity;
				 decay.Normalize();
				 decay *= f;

		if(length >= decay.Length())
			sub_velocity -= decay;
		else
			sub_velocity = Vector2D(0, 0);
		

		// Move the sub while correcting its heading for any collisions
		position = collider.TryMove(position, sub_velocity, 15.0, &info);

		// return false if the sub hit something while trying to move
		if(info.hit_flag != HF_NO_HIT)
			ret = false;
	}

	return ret;
}

/* this function is called by TryMove() when a collision happens */
void MCollider::OnCollision(COLLISION_INFO *const collision_info)
{
	switch(collision_info->hit_flag)
	{
		case HF_NO_HIT:
			/* this function wont ever be called for this flag, but it is passed
			   to the user's collision info when no collision has occured */
			break;
		case HF_MAP:
			/* change this to rebound when its implemented */
			//collision_info->reponse = RESPONSE_SLIDE;
			collision_info->reponse = RESPONSE_REBOUND;
			break;
		case HF_FISH:
			/* ignore this collision because fish are consumed when they are hit */
			collision_info->reponse = RESPONSE_IGNORE;
			break;
		case HF_MINE:
			/* don't bother moving the ship, it just blew up! */
			collision_info->reponse = RESPONSE_STOP;
			break;
		default:

			break;
	}
}