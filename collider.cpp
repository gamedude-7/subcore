#include "collider.h"

Collider::Collider()
{

}

Collider::~Collider()
{

}

bool Collider::SetMap(const SubCoreMap *sc_map)
{
	/* store a pointer to the selected map */
	map = (SubCoreMap*)sc_map;
	return true;
}

Vector2D Collider::TryMove(Vector2D &position, Vector2D &velocity, double obj_radius, COLLISION_INFO *info)
{
	/* clear all collision information */
	memset(info, 0, sizeof(COLLISION_INFO));

	double T; /* time of collision along the movement */
	Vector2D P; /* center of the object at time of collision */
	Vector2D C; /* point where the object makes contact with the line or circle */

	/* find the start and end point of the object's path */
	Vector2D obj_start = position;
	Vector2D obj_end = position + velocity;

	bool found_collision;
	int collisions = 0;

	obj_border = obj_radius + SAFE_DIST;

	/* loop until no collisions are found, or the object cannot be redirected */
	do
	{
		info->base = obj_start;

		/* no collisions have yet been found with the current velocity vector */
		found_collision = false;

		ax1 = min(obj_start.x, obj_end.x) - obj_border;
		ay1 = min(obj_start.y, obj_end.y) - obj_border;
		ax2 = max(obj_start.x, obj_end.x) + obj_border;
		ay2 = max(obj_start.y, obj_end.y) + obj_border;

		/* loop through all segments in each loop and search for the closest collision */
		for(unsigned int loop = 0; loop < map->borders_p.size(); loop++)
		{
			for(unsigned int seg = 0; seg < map->borders_p[loop].size(); seg++)
			{
				thisEdge = &map->borders_p[loop][seg];
				
				bx1 = min(thisEdge->v1.x, thisEdge->v2.x);
				by1 = min(thisEdge->v1.y, thisEdge->v2.y);
				bx2 = max(thisEdge->v1.x, thisEdge->v2.x);
				by2 = max(thisEdge->v1.y, thisEdge->v2.y);

				// early out if bounding boxes do not collide
				if(ax2 < bx1 || ax1 > bx2
				|| ay2 < by1 || ay1 > by2)
					continue;

				if(LineCollision(obj_start, obj_end, obj_radius, map->borders_p[loop][seg], &P, &C, &T))
				{
					/* if even one collisions are found, the object needs to be redirected */
					found_collision = true;

					/* store the collision info if this collision if it is the first, or nearest one */
					TryStoreCollision(info, P, C, T, loop, HF_MAP);
				}
			}
		}
		
		/* if a collision was found, try to redirect the object and avoid it */
		if(found_collision == true)
		{
			/* call this virtual function to let user choose how to respond to the collision */
			OnCollision(info);

			switch(info->reponse)
			{
				case RESPONSE_SLIDE: /* ball slides along surface on collision */
				{
					/* find the current velocity vector and it's length */
					Vel = obj_end - obj_start;
					length = Vel.Length();

					/* get velocity remaining after the collision */
					Remainder = Vel - info->position;

					/* get the sliding plane of the collision */
					SlideVec = (info->contact_point - info->position).Perp();
					
					/* project the remaing velocity onto the sliding plane */
					s = double(Remainder * SlideVec) / double(SlideVec * SlideVec);
					SlideVec *= s;

					/* check if the object moved a significant amount before colliding */
					if(length > SAFE_DIST)
					{
						/* move the start point up as far as possible without colliding */
						obj_start += (Vel * (info->t - SAFE_DIST));
					}

					/* add the redirected(sliding) vector to the new start position */
					obj_end = obj_start + SlideVec;

					/* update the velocity vector to the new sliding direction */
					velocity = SlideVec / SlideVec.Length() * velocity.Length(); /* not applied until next frame */
					break;
				}
				case RESPONSE_REBOUND:
				{
					/* find the current velocity vector and it's length */
					Vel = obj_end - obj_start;
					length = Vel.Length();

					/* get velocity remaining after the collision */
					Remainder = Vel - info->position;

					/* get the normal of the plane of collision */
					Normal = info->contact_point - info->position;
					Normal.Normalize();
					
					/* generate the reflection of the remaining velocity */
					Reflection = (Normal * 2) * (Remainder * Normal) - Remainder;

					/* reverse the reflection because its still pointing out the back */
					Reflection.Reverse();
					
					/* check if the object moved a significant amount before colliding */
					if(info->t > SAFE_DIST)
					{
						/* move the start point up as far as possible without colliding */
						obj_start += (Vel * (info->t - SAFE_DIST));
					}

					/* add the redirected(reflected) vector to the new start position*/
					obj_end = obj_start + Reflection;

					/* update the velocity vector to the new reflected direction */
					velocity = Reflection / Reflection.Length() * velocity.Length(); /* not applied until next frame */

					break;
				}
				case RESPONSE_STOP:
					// Add stop code here

					break;
			}
			collisions++;
		}
	/* if a collision was found and redirected, check for collision again */
	}while((found_collision == true) && (collisions < 5)); //give up after 5 attemps

	/* while() exited because collisions >= 5. Cannot redirect, use old position */
	if(found_collision == true)
	{
		obj_end = obj_start;
	}

	/* return the final position of the object */
	return obj_end;
}

bool Collider::TryStoreCollision(COLLISION_INFO *info, Vector2D &P, Vector2D &C, double T, int index, int flag)
{
	bool ret = false;
	
	/* store all the info if this is the first or nearest collision */
	if(info->hit_flag == HF_NO_HIT || T < info->t)
	{
		info->t = T;
		info->position = P;
		info->contact_point = C;
		info->index = index;
		info->hit_flag = flag;
		ret = true;
	}
	
	return ret;
}

bool Collider::LineCollision(Vector2D &start_, Vector2D &end_, double obj_radius, LINESEGMENT &edge_, Vector2D *rel_position, Vector2D *rel_contact_point, double *rel_time)
{
    
    Velocity = end_ - start_;		/* local(0, 0) velocity vector */
    Edge = edge_.v2 - edge_.v1;	/* local(0, 0) edge */

	/* find the determinant of the current velocity vector and the line */
    det = Velocity.Det(Edge);
	
	/* set found_collision to false before checking for collision */
	bool found_collision = false;

	/*  if the determinant is 0, the Velocity and Line are parallel and
		the object can only collide with the endpoints of the line. */
	if(det != 0.0f)
	{
		/* make sure the edge's normal is pointing towards the incoming velocity vector */
		if(det < 0)
		{
			EdgeNormal = Edge.Perp() / Edge.Length();
		}
		else
		{
			EdgeNormal = Edge.Perp() / -Edge.Length();
		}

		/* make the normal the length of the object's radius to use it as an offset */
		EdgeNormal *= obj_radius;

		/* offset the start of the velocity vector to get the point where the circle
			contacts the edge instead of its intersection with the velocity vector */
		tBasis = start_ - EdgeNormal;
		tBasis = edge_.v1 - tBasis;
		
		/* paranormal activity */
		u = tBasis.Det(Edge) / det;
		v = tBasis.Det(Velocity) / det;

		/* if the contact point is contained on both the line and the velocity, then a collision happened*/
		if(u >= 0.0f && u <= 1.0f && v >= 0.0f && v <= 1.0f)
		{
			/* store the collision info */
			*rel_position = Velocity * u;
			*rel_contact_point = (*rel_position) - EdgeNormal;
			*rel_time = u;
			found_collision = true;
		}
	}

	/* if the Line and Velocity were parallel, or there was no collision
		then the endpoints of the line must be checked for collision */
	if(found_collision == false)
	{
		
		// some general information that will be needed later
		obj_rsq = obj_radius * obj_radius;
		length = Velocity.Length();
		vel_dot_vel = Velocity * Velocity;
		
		/* translate both vertices into the movement vector's local space */
		Vert1 = edge_.v1 - start_;
		Vert2 = edge_.v2 - start_;

		/* find the closest point on the velocity vector to the vertex */
		t = (Vert1 * Velocity) / vel_dot_vel;
		P = Velocity * t;

		/* find the smallest distance from the velocity vector to the vertex */
		dsq = Vert1.DistanceSq(P);

		/* check if a collision with the vertex is possible at any point along the object's path */
		if(dsq < obj_rsq)
		{
			/* find out exactly where the object would at time of collision */
			t -= (sqrt(fabs(obj_rsq - dsq)) / length);

			/* check if that position is contained in the movement vector */
			if(t >= 0.0f && t <= 1.0f)
			{
				/* store the collision data */
				*rel_position = Velocity * t;
				*rel_contact_point = Vert1;
				*rel_time = t;
				found_collision = true;
			}
		}

		/* find the closest point on the velocity vector to the second vertex */
		t = (Vert2 * Velocity) / vel_dot_vel;
		P = Velocity * t;

		/* find the smallest distance from the velocity vector to the vertex */
		dsq = Vert2.DistanceSq(P);

		/* check if a collision with the vertex is possible at any point along the object's path */
		if(dsq < obj_rsq)
		{
			/* find out exactly where the object would at time of collision */
			t -= (sqrt(fabs(obj_rsq - dsq)) / length);

			/* check if that position is contained in the movement vector */
			if(t >= 0.0f && t <= 1.0f)
			{
				/* check if this is the closest collision incase the object collided with both vertices */
				if(found_collision == false || t < (*rel_time))
				{
					/* store the collision data */
					*rel_position = Velocity * t;
					*rel_contact_point = Vert2;
					*rel_time = t;
					found_collision = true;
				}
			}
		}
	}

	/* return true if a collision has happened */
	return found_collision;
}