#include <exception>
#include "Enemy.h"


Enemy::Enemy()
{	
	image = NULL;
	
	position = Vector2D(0, 0);
	velocity = Vector2D(0, 0);
}

Enemy::~Enemy()
{
	if(image != NULL)
	{
		delete image;
		image = NULL;
	}
}

int Enemy::LoadSprite(const char *filename, int x, int y, int width, int height, int rows, int columns, int alpha)
{
	int ret = 0;

	if(image != NULL) delete image;

	image = new Sprite;

	if(image->Init(filename, x, y, width, height, rows, columns, alpha) != 0)
	{
		delete image;
		image = NULL;
		ret = -1;
	}
	else
	{
		//image->visible = false;
	}

	return ret;
}

void Enemy::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{	
	if(image != NULL)
	{
		image->setPosition((int)position.x + offset_x - image->getTileWidth()/2, (int)position.y + offset_y - image->getTileHeight()/2);
		image->Draw(screen);
	}
}

void Enemy::Update(float speedFactor, int num_frames)
{
	if(isVisible())
	{
		position += (velocity * speedFactor);
		image->Animate(0, image->getTileX(), num_frames, true);
	}
}

void Enemy::SetSpriteRow(Uint16 row)
{
	if(image != NULL) image->setRow(row);
}

void Enemy::SetSpriteColumn(Uint16 col)
{
	if(image != NULL) image->setCurrentFrame(col);
}

Uint16 Enemy::GetSpriteRow()
{
	int ret = 0;
	if(image != NULL) ret = image->getRow();
	return ret;
}

Uint16 Enemy::GetSpriteColumn()
{
	int ret = 0;
	if(image != NULL) ret = image->getCurrentFrame();
	return ret;
}

void Enemy::SetVisible(bool visible)
{
	if(image != NULL) image->visible = visible;
}

bool Enemy::isVisible()
{
	bool visible = false;
	if(image != NULL) 
		visible = (image->visible == 1);
	return visible;
}

Vector2D Enemy::GetPosition()
{
	return position;
}

void Enemy::SetPosition(Vector2D &pos)
{	
	position = pos;
}

void Enemy::SetPosition(double x, double y)
{
	position = Vector2D(x, y);
}

Vector2D Enemy::GetVelocity()
{
	return velocity;
}

void Enemy::SetVelocity(Vector2D &vel)
{
	velocity = vel;
}

void Enemy::SetVelocity(double x, double y)
{
	velocity = Vector2D(x, y);
}

void Enemy::SetHealth(int health)
{
	this->health = health;
}

int Enemy::GetHealth()
{
	return health;
}


/********************************************** Turret *******************************************************/

/********************************************** Turret *******************************************************/

Turret::Turret()
{
	this->position = Vector2D(0, 0);	
	attack_vector = Vector2D(0, 0);
	Enemy::LoadSprite("Images/SC_SPRITE_Turret.png", 0, 0, 70, 70, 1, 24);
	plasmaBall = new PlasmaBall(50, 20, "Images/SC_ART_PlasmaBall.PNG", 1000);
}

Turret::Turret(double x, double y)
{
	this->position = Vector2D(x, y);
	attack_vector = Vector2D(0, 0);
	Enemy::LoadSprite("Images/SC_SPRITE_Turret.png", 0, 0, 70, 70, 1, 24);
	plasmaBall = new PlasmaBall(50, 20, "Images/SC_ART_PlasmaBall.png", 1000);
}

Turret::Turret(Vector2D &position)
{
	this->position = position;
	attack_vector = Vector2D(0, 0);
	Enemy::LoadSprite("Images/SC_SPRITE_Turret.png", 0, 0, 70, 70, 1, 24);
	plasmaBall = new PlasmaBall(50, 20, "Images/SC_ART_PlasmaBall.png", 1000);	
}

Turret::~Turret()
{
	if(plasmaBall != NULL) delete plasmaBall;
	plasmaBall = NULL;
}

int Turret::DoDamage(int damage)
{
	int health = Enemy::GetHealth();
	health -= damage;
	if(health < 0) health = 0;
	Enemy::SetHealth(health);
	return health;
}

void Turret::Kill()
{
	Enemy::SetHealth(0);
	Enemy::SetVisible(false);
}

int Turret::Detect(Vector2D &sub_pos) // get attack vector
{
	sub_position = sub_pos;
	attack_vector = sub_position - position;

	angle = attack_vector.Angle();
	angle += -10 + rand() % 20 + 1 ;
	Aim( angle );
	double degrees = 0;
	for (int j = 0; j < 24; j++, degrees += 15.0)
	{
		if (angle >= degrees - 7.5 && angle <= degrees + 7.5)
		{			
			image->setCurrentFrame(j); // set current frame for turret
			break;
		}
	}

	return 0;
}

void Turret::Update(double speedFactor , int num_frames)
{
	
	if (attack_vector.Length() < TURRET_RANGE && plasmaBall->TimeSinceFired() > plasmaBall->GetWeaponCoolTime())
	{
		plasmaBall->Reload(); // keep turrets firing
		
		Vector2D plasma_spawn = position;
		Vector2D vec = turret_aim_direction * 50;
		plasma_spawn.x += (double)(image->getTileWidth() / 2 + vec.x-37);
		plasma_spawn.y += (double)(image->getTileHeight() / 2 + vec.y-37);
		int frame = (int) (image->getCurrentFrame());
		int row = frame; // set current row for plasma to the current frame of the turret
		plasmaBall->Fire(plasma_spawn, attack_vector, row, PLASMA_BALL_SPEED);
		
	}
	
	plasmaBall->UpdateBullets(speedFactor, position);
}

void Turret::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	plasmaBall->Draw(screen, offset_x, offset_y);
	Enemy::Draw(screen, offset_x, offset_y);	
}

void Turret::Aim( double angleInDegrees ) // assumes angleInDegrees is between 0 and 360
{
	double radianAngle = angleInDegrees*3.14/180.0;
	
	/*while (angleInDegrees > 90 ) 
		angleInDegrees -= 90;*/
	
	attack_vector = Vector2D( cos(radianAngle), -sin(radianAngle));

	turret_aim_direction = attack_vector;
	turret_aim_direction.Normalize();
}
/********************************************** Roaming Drone *******************************************************/
RoamingDrone:: ~RoamingDrone()
{
	ffll_close_model(current_state);
}

RoamingDrone::RoamingDrone()
{

}

RoamingDrone::RoamingDrone(double x, double y, UndirectedGraph graph, std::vector<SEGMENTLOOP> mapEdgeBorders)
{
	this->position = Vector2D(x, y);
	Enemy::LoadSprite("Images/DRONE.png", 0, 0);
	range = 100;
	range_zone = 2; //far
	health = 100.0;
	CurrentState = PATROL;
	current_state = ffll_new_model();
	int ret_val = (int)ffll_load_fcl_file(current_state, "Roamingdrone.fcl");
	if (ret_val < 0)
	{
		cout << "Error Opening fcl file";
		// make sure the "working directory" in "Project | Settings..."
		// is set to the executable's directory if running from the MSVC IDE
	}
	state_child = ffll_new_child(current_state);	
	borders = mapEdgeBorders;
	astar = AStar(graph);
	nextPathIndex = 0;
	foundCollision = false;
	//this->astar = astar;
}

RoamingDrone::RoamingDrone(Vector2D &position)
{
	this->position = position;
	Enemy::LoadSprite("Images/DRONE.png", 0, 0);
	range = INT_MAX;
	range_zone = 2; //far
	health = 100.0;
	CurrentState = PATROL;
	current_state = ffll_new_model();
	int ret_val = (int)ffll_load_fcl_file(current_state, "Roamingdrone.fcl");
	if (ret_val < 0)
	{
		cout << "Error Opening fcl file";
		// make sure the "working directory" in "Project | Settings..."
		// is set to the executable's directory if running from the MSVC IDE
	}
	state_child = ffll_new_child(current_state);
}

void RoamingDrone::Spawn(double x, double y)
{

}

void RoamingDrone::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Enemy::Draw(screen, offset_x, offset_y);
	int fg_x = (int)position.x + offset_x;
	int fg_y = (int)position.y + offset_y;
	SDL_Rect rc_dest = {fg_x, fg_y, 200, 120};
	std::stringstream value;
	value << foundCollision;
	SDL_Color white = {0xFF, 0xFF, 0xFF};

	text = new SDLFont("arial.ttf", 36, white, TTF_STYLE_BOLD);
	text->PrintText(value.str(), screen, &rc_dest, PT_LEFT | PT_VCENTER);
	delete text;
}

int RoamingDrone::DoDamage(int damage)
{
	int health = Enemy::GetHealth();
	health -= damage;
	if(health < 0) health = 0;
	Enemy::SetHealth(health);
	return health;
}

void RoamingDrone::Kill()
{
	Enemy::SetHealth(0);
	Enemy::SetVisible(false);
}

void RoamingDrone::UpdateState(Vector2D submarinePosition, double speed_scale)
{
		int state = 0;
		int success = 0;
		Vector2D vec = submarinePosition - position; // get vector between sub and drone
		distance = vec.Length();
						
		if (ffll_set_value(current_state, state_child, ENEMY_HEALTH, health) == -1)
			cout <<"drone health error";
		if (ffll_set_value(current_state, state_child, PLAYER_HEALTH, 100.0) == -1)
			cout <<"PLAYER_HEALTH error";
		if (ffll_set_value(current_state, state_child, RADIUS, distance)==-1)
			cout <<"RADIUS ERROR";
		
		state = (int)(ffll_get_output_value(current_state,state_child)+0.5); // add 0.5 to round the double to an int		
		
		switch(state)
		{
			case 1: // attack				
				ChangeState(ATTACK);				
				Attack(submarinePosition,speed_scale);			
				break;
			case 2: // patrol				
				ChangeState(PATROL);				
				Patrol();
				break;
			case 3: // deceased
				ChangeState(DECEASED);
				Deceased();	

		}
}

void RoamingDrone::Attack(Vector2D submarinePosition, double speed_scale)
{	
	Vector2D subVector = submarinePosition - this->position;
	double subDistance = subVector.Length(); // distance to the sub
	double distanceToNextNode = 0;

	Vector2D pathVector, nextVertex;
	LINESEGMENT s1; // line segment 1 
	s1.v2 = submarinePosition;
	s1.v1 = position;

	foundCollision = false; // reset found collision back to false
	for(Uint16 i = 0; i < borders.size(); i++)
	{
		for(Uint16 seg = 0; seg < borders[i].size(); seg++)
		{
			if (s1.intersect(borders[i][seg]))
			{
				foundCollision = true;
				break;
			}
		}
	}
	

	if(foundCollision)
	{
		//find path around nodes
		
		//if(already on path)	 
		if ( !path.empty() )
		{

			//	move towards next node
			
			nextVertex = path[nextPathIndex];							
			pathVector = nextVertex - this->position;		
			
			distanceToNextNode = pathVector.Length();
			pathVector.Normalize();
			attackVector = pathVector * ATTACK_SPEED * speed_scale;

			if (distanceToNextNode < 5) // if its very close to the node 
			{			
				nextPathIndex++; // go to next node				
			}

			if ( nextPathIndex >= path.size() )
			{
				nextPathIndex = 0;
				path.clear();
			}
		}
		else
		{
			nextPathIndex = 0;

			//	find way to path, resume following path
			astar.CreatePathToPosition(position, submarinePosition, path);

			if (path.size() > 0)
			{
				nextVertex = path[nextPathIndex];										
			}

			pathVector = nextVertex - this->position;			
			pathVector.Normalize(); 
			attackVector = pathVector * ATTACK_SPEED * speed_scale;				

		}

	}
	else
	{
		//clear A*


		path.empty();
		nextPathIndex = 0;
		// move straight towards sub
		subVector.Normalize();
		attackVector = subVector * ATTACK_SPEED * speed_scale;	
		

	}

	position += attackVector;

}

void RoamingDrone:: Patrol()
{

}

void RoamingDrone:: Deceased()
{
	
}




//********************************************** MiniBoss *******************************************************/
MiniBoss::MiniBoss()
{	
}

MiniBoss:: ~MiniBoss()
{

}



//********************************************** Final Boss *******************************************************/
FinalBoss::FinalBoss()
{	
}

FinalBoss:: ~FinalBoss()
{

}


/********************************************** Angler Fish *******************************************************/
//
//AnglerFish::AnglerFish(double x, double y)
//{	
//	health = 100;
//	this->position = Vector2D(x, y);
//	Enemy::LoadSprite("Images/ANGLER.png", 0, 0);
//}
//
//AnglerFish:: ~AnglerFish()
//{
//
//}
//
//void AnglerFish::Kill()
//{
//	Enemy::SetHealth(0);
//	Enemy::SetVisible(false);
//}
AnglerFish:: ~AnglerFish()
{
	ffll_close_model(current_state);
}

AnglerFish::AnglerFish()
{

}

AnglerFish::AnglerFish(double x, double y, UndirectedGraph graph, std::vector<SEGMENTLOOP> mapEdgeBorders)
{
	this->position = Vector2D(x, y);
	Enemy::LoadSprite("Images/ANGLER.png", 0, 0);
	range = 100;
	range_zone = 2; //far
	health = 100.0;
	CurrentState = PATROL;
	current_state = ffll_new_model();
	int ret_val = (int)ffll_load_fcl_file(current_state, "AnglerFish.fcl");
	if (ret_val < 0)
	{
		cout << "Error Opening fcl file";
		// make sure the "working directory" in "Project | Settings..."
		// is set to the executable's directory if running from the MSVC IDE
	}
	state_child = ffll_new_child(current_state);	
	borders = mapEdgeBorders;
	astar = AStar(graph);
	//this->astar = astar;
}

AnglerFish::AnglerFish(Vector2D &position)
{
	this->position = position;
	Enemy::LoadSprite("Images/DRONE.png", 0, 0);
	range = INT_MAX;
	range_zone = 2; //far
	health = 100.0;
	CurrentState = PATROL;
	current_state = ffll_new_model();
	int ret_val = (int)ffll_load_fcl_file(current_state, "AnglerFish.fcl");
	if (ret_val < 0)
	{
		cout << "Error Opening fcl file";
		// make sure the "working directory" in "Project | Settings..."
		// is set to the executable's directory if running from the MSVC IDE
	}
	state_child = ffll_new_child(current_state);
}

void AnglerFish::Spawn(double x, double y)
{

}

int AnglerFish::DoDamage(int damage)
{
	int health = Enemy::GetHealth();
	health -= damage;
	if(health < 0) health = 0;
	Enemy::SetHealth(health);
	return health;
}

void AnglerFish::Kill()
{
	Enemy::SetHealth(0);
	Enemy::SetVisible(false);
}

void AnglerFish::UpdateState(Vector2D submarinePosition, double speed_scale)
{
		int state = 0;
		int success = 0;
		Vector2D vec = submarinePosition - position; // get vector between sub and drone
		distance = vec.Length();
						
		if (ffll_set_value(current_state, state_child, ENEMY_HEALTH, health) == -1)
			cout <<"drone health error";
		if (ffll_set_value(current_state, state_child, PLAYER_HEALTH, 100.0) == -1)
			cout <<"PLAYER_HEALTH error";
		if (ffll_set_value(current_state, state_child, RADIUS, distance)==-1)
			cout <<"RADIUS ERROR";
		
		state = (int)(ffll_get_output_value(current_state,state_child)+0.5); // add 0.5 to round the double to an int		
		
		switch(state)
		{
			case 1: // attack
				//CurrentState=ATTACK;
				ChangeState(ATTACK);
				//ChangeState(CurrentState);
				Attack(submarinePosition,speed_scale);
				break;
			case 2: // patrol
				//CurrentState=PATROL;
				ChangeState(PATROL);
				//ChangeState(CurrentState);
				Patrol();
				break;
			case 3: // deceased
				ChangeState(DECEASED);
				//CurrentState=DECEASED;
				//ChangeState(CurrentState);
				Deceased();	

		}
}

void AnglerFish::Attack(Vector2D submarinePosition, double speed_scale)
{	
	Vector2D subVector = submarinePosition - this->position;
	double subDistance = subVector.Length(); // distance to the sub
	double distanceToNextNode = 0;

	Vector2D pathVector, nextVertex;
	LINESEGMENT s1; // line segment 1 
	s1.v2 = submarinePosition;
	s1.v1 = position;
	/*Collider collider;
	collider.SetMap
	COLLISION_INFO info;*/

	foundCollision = false;
	for(Uint16 i = 0; i < borders.size(); i++)
	{
		for(Uint16 seg = 0; seg < borders[i].size(); seg++)
		{
			if (s1.intersect(borders[i][seg]))
			{
				foundCollision = true;
				break;
			}
		}
	}
	//

	if(foundCollision)
	{
		//find path around nodes
		
		//if(already on path)	 
		if ( !path.empty() )
		{

			//	move towards next node
			
			nextVertex = path[nextPathIndex];							
			pathVector = nextVertex - this->position;		
			
			distanceToNextNode = pathVector.Length();
			pathVector.Normalize();
			attackVector = pathVector * ATTACK_SPEED * speed_scale;

			if (distanceToNextNode < 5) // if its very close to the node 
			{			
				nextPathIndex++; // go to next node				
			}
			if ( nextPathIndex >= path.size() )
			{
				nextPathIndex = 0;
				path.clear();
			}
		}
		else
		{
			nextPathIndex = 0;
			//	find way to path, resume following path
			astar.CreatePathToPosition(position, submarinePosition, path);

			if (path.size() > 0)
			{
				nextVertex = path[nextPathIndex];										
			}
			pathVector = nextVertex - this->position;	
		
			pathVector.Normalize(); 
			attackVector = pathVector * ATTACK_SPEED * speed_scale;				

		}
		
	}
	else
	{
		path.empty();
		nextPathIndex = 0;
		// move straight towards sub
		subVector.Normalize();
		attackVector = subVector * ATTACK_SPEED * speed_scale;	
		
	}

	position += attackVector;
	//Vector2D subVector = submarinePosition - position;
	//double subDistance = subVector.Length(); // distance to the sub
	// 
	//LINESEGMENT s1; // line segment 1 
	//s1.v2 = submarinePosition;
	//s1.v1 = position;
	//
	//if (path.empty())
	//{
	//	astar.CreatePathToPosition(position,submarinePosition,path);
	//	nextPathIndex = 0;
	//}
	//else 
	//{
	//	if ( nextPathIndex >= path.size() )
	//	{
	//		attackVector = submarinePosition - position; // get vector between sub and drone
	//		distance = attackVector.Length();		
	//		path.clear();
	//		astar.CreatePathToPosition(position,submarinePosition,path);// recreate the path
	//		if (path.size() > 0)
	//		{
	//			nextPathIndex = 0;
	//		}
	//	}
	//	else
	//	{
	//		list< Vector2D >::iterator it = path.begin();
	//		if (nextPathIndex==0)
	//		{
	//			Vector2D pathVector = (Vector2D)*it;
	//			attackVector = pathVector - position;	
	//			distance = attackVector.Length();	
	//		}
	//		for (Uint32 i = 0; i < nextPathIndex && it != path.end(); it++,i++)
	//		{

	//			Vector2D pathVector = (Vector2D)*it;
	//			attackVector = pathVector - position;	
	//			distance = attackVector.Length();			
	//		}			
	//		if (distance < 5)
	//		{			
	//			nextPathIndex++;						
	//		}
	//		if (subDistance < distance)
	//		{
	//			bool collisionFound = false;
	//			for (vector<SEGMENTLOOP>::iterator it = borders.begin(); it!=borders.end(); it++)
	//			{
	//				SEGMENTLOOP segments = (SEGMENTLOOP)*it;
	//				for (Uint32 i=0; i < segments.size(); i++)
	//				{
	//					if (s1.intersect(segments[i]))
	//					{
	//						collisionFound = true;
	//					}
	//				}
	//			}
	//			if (!collisionFound)
	//			{
	//				attackVector = subVector;
	//				distance = subDistance;
	//			}
	//		}
	//	}
	//}
	//
	//if( distance > 0) // set speed
	//{
	//	// normalize
	//	attackVector /= distance;			
	//}
	//// set length to attack speed, and scale it for the FPS
	//attackVector = attackVector * ATTACK_SPEED * speed_scale;
	//position+=attackVector;

}

void AnglerFish:: Patrol()
{
	
}

void AnglerFish:: Deceased()
{
	
}

/********************************************** Electric Eel *******************************************************/

//ElectricEel::ElectricEel(double x, double y)
//{	
//	this->position = Vector2D(x, y);
//	Enemy::LoadSprite("Images/EEL.png", 0, 0);
//}
//
//ElectricEel:: ~ElectricEel()
//{
//
//}
//
//void ElectricEel::Kill()
//{
//	Enemy::SetHealth(0);
//	Enemy::SetVisible(false);
//}
/********************************************** ElectricEel *******************************************************/
ElectricEel:: ~ElectricEel()
{
	ffll_close_model(current_state);
}

ElectricEel::ElectricEel()
{

}

ElectricEel::ElectricEel(double x, double y, UndirectedGraph graph, std::vector<SEGMENTLOOP> mapEdgeBorders)
{
	this->position = Vector2D(x, y);	
	Enemy::LoadSprite("Images/ElectricEel.png", 0, 0, 120, 120, 6, 12);
	range = 100;
	range_zone = 2; //far
	health = 100;
	CurrentState = PATROL;
	current_state = ffll_new_model();
	int ret_val = (int)ffll_load_fcl_file(current_state, "ElectricEel.fcl");
	if (ret_val < 0)
	{
		cout << "Error Opening fcl file";
		// make sure the "working directory" in "Project | Settings..."
		// is set to the executable's directory if running from the MSVC IDE
	}
	state_child = ffll_new_child(current_state);	
	borders = mapEdgeBorders;
	astar = AStar(graph);
	nextPathIndex = 0;
	foundCollision = false;
	attack_speed = 2.5;
	attackVector = Vector2D(0,0);
}


void ElectricEel::Spawn(double x, double y)
{

}

void ElectricEel::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Enemy::Draw(screen, offset_x, offset_y);
	int fg_x = (int)position.x + offset_x;
	int fg_y = (int)position.y + offset_y;
	SDL_Rect rc_dest = {fg_x, fg_y, 200, 120};
	std::stringstream value;
	value << foundCollision;
	SDL_Color white = {0xFF, 0xFF, 0xFF};

	/*text = new SDLFont("arial.ttf", 36, white, TTF_STYLE_BOLD);
	text->PrintText(value.str(), screen, &rc_dest, PT_LEFT | PT_VCENTER);
	delete text;*/
}

int ElectricEel::DoDamage(int damage)
{
	int health = Enemy::GetHealth();
	health -= damage;
	if(health < 0) health = 0;
	Enemy::SetHealth(health);
	return health;
}

void ElectricEel::Kill()
{
	Enemy::SetHealth(0);
	Enemy::SetVisible(false);
	ChangeState(DECEASED);	
}

void ElectricEel::UpdateState(Vector2D submarinePosition, double speed_scale, int frame_incr)
{
		int state = 0;
		int success = 0;
		Vector2D vec = submarinePosition - position; // get vector between sub and drone
		distance = vec.Length();
						
		if (ffll_set_value(current_state, state_child, ENEMY_HEALTH, (double)health) == -1)
			cout <<"eel health error";
		if (ffll_set_value(current_state, state_child, PLAYER_HEALTH, 100.0) == -1)
			cout <<"PLAYER_HEALTH error";
		if (ffll_set_value(current_state, state_child, RADIUS, distance)==-1)
			cout <<"RADIUS ERROR";
		
		state = (int)(ffll_get_output_value(current_state,state_child)+0.5); // add 0.5 to round the double to an int		
		
		Sprite* s = (Sprite*)GetSpritePtr();
		s->Animate(0,11,frame_incr,true);

		switch(state)
		{
			case 0:
				ChangeState(CHASE);
				Attack(submarinePosition, speed_scale);	
				if (s->getCurrentFrame()==0)
				{
					if ( attackVector.x > 0 )
					{
						s->setRow( 0 );
					}
					else if ( attackVector.x < 0)
					{
						s->setRow( 3 );
					}
				}				
				break;
			case 1: // attack				
				ChangeState(ATTACK);
				Attack(submarinePosition, speed_scale);				
				if (s->getCurrentFrame()==0)
				{
					if ( attackVector.x > 0 )
					{
						s->setRow( 1 );
					}
					else if ( attackVector.x < 0)
					{
						s->setRow( 4 );
					}
				}
				break;
			case 2: // patrol				
				ChangeState(PATROL);				
				Patrol();
				break;
			case 3: // deceased
				ChangeState(DECEASED);
				Deceased();	

		}
}

void ElectricEel::Attack(Vector2D submarinePosition, double speed_scale)
{	
	Vector2D subVector = submarinePosition - this->position;
	double subDistance = subVector.Length(); // distance to the sub
	double distanceToNextNode = 0;

	Vector2D pathVector, nextVertex;
	LINESEGMENT s1; // line segment 1 
	s1.v2 = submarinePosition;
	s1.v1 = position;

	foundCollision = false; // reset found collision back to false
	for(Uint16 i = 0; i < borders.size(); i++)
	{
		for(Uint16 seg = 0; seg < borders[i].size(); seg++)
		{
			if (s1.intersect(borders[i][seg]))
			{
				foundCollision = true;
				break;
			}
		}
	}
	

	if(foundCollision)
	{
		//find path around nodes
		
		//if(already on path)	 
		if ( !path.empty() )
		{

			//	move towards next node
			
			nextVertex = path[nextPathIndex];							
			pathVector = nextVertex - this->position;		
			
			distanceToNextNode = pathVector.Length();
			pathVector.Normalize();
			attackVector = pathVector * attack_speed * speed_scale;

			if (distanceToNextNode < 5) // if its very close to the node 
			{			
				nextPathIndex++; // go to next node				
			}

			if ( nextPathIndex >= path.size() )
			{
				nextPathIndex = 0;
				path.clear();
			}
		}
		else
		{
			nextPathIndex = 0;

			//	find way to path, resume following path
			astar.CreatePathToPosition(position, submarinePosition, path);

			if (path.size() > 0)
			{
				nextVertex = path[nextPathIndex];										
			}

			pathVector = nextVertex - this->position;			
			pathVector.Normalize(); 
			attackVector = pathVector * attack_speed * speed_scale;				

		}

	}
	else
	{

		path.empty();
		nextPathIndex = 0;
		// move straight towards sub
		subVector.Normalize();
		attackVector = subVector * attack_speed * speed_scale;	
		

	}

	position += attackVector;

}

void ElectricEel::Patrol()
{

}

void ElectricEel::Deceased()
{
	
}

/********************************************** Pirate Ship *******************************************************/

PirateShip::PirateShip(double x, double y)
{	
	this->position = Vector2D(x, y);
	this->SetHealth(2000);
	Enemy::LoadSprite("Images/SC_ART_PirateShip.png", 0, 0, 900, 375, 1, 16 );

}

PirateShip:: ~PirateShip()
{

}

void PirateShip::Kill()
{
	Enemy::SetHealth(0);
	Enemy::SetVisible(false);
}

int PirateShip::DoDamage(int damage)
{
	int health = Enemy::GetHealth();
	health -= damage;
	if(health < 0)
	{
		health = 0;
	}
	Enemy::SetHealth(health);
	return health;
}

void PirateShip::Update( Turret *turret, float speedFactor, int num_frames )
{
	//double angle = attack_vector.Angle();
	
}

int PirateShip::Detect(Vector2D &sub_pos) // get attack vector
{
	sub_position = sub_pos;
	attack_vector = sub_position - (position);

	double angle = attack_vector.Angle();
	double degrees = 0;
	for (int i = 0; i < 16; i++, degrees += 22.5)
	{
		if (angle >= degrees && angle <= degrees + 22.5)
		{			
			image->setCurrentFrame(i);
			break;
		}
	}

	return 0;
}

/********************************************** Sting Ray *******************************************************/	

//StingRay::StingRay(double x, double y)
//{	
//	this->position = Vector2D(x, y);
//	Enemy::LoadSprite("Images/STING.png", 0, 0, 120, 120, 10, 16);
//}
//
//StingRay:: ~StingRay()
//{
//
//}
//
//void StingRay::Kill()
//{
//	Enemy::SetHealth(0);
//	Enemy::SetVisible(false);
//}

StingRay:: ~StingRay()
{
	ffll_close_model(current_state);
}

StingRay::StingRay()
{

}

StingRay::StingRay(double x, double y, UndirectedGraph graph, std::vector<SEGMENTLOOP> mapEdgeBorders)
{
	this->position = Vector2D(x, y);
	Enemy::LoadSprite("Images/SC_ART_StingRay.png", 0, 0, 120, 120, 8, 15);
	range = 100;
	range_zone = 2; //far
	health = 100.0;
	CurrentState = PATROL;
	current_state = ffll_new_model();
	int ret_val = (int)ffll_load_fcl_file(current_state, "StingRay.fcl");
	if (ret_val < 0)
	{
		cout << "Error Opening fcl file";
		// make sure the "working directory" in "Project | Settings..."
		// is set to the executable's directory if running from the MSVC IDE
	}
	state_child = ffll_new_child(current_state);	
	borders = mapEdgeBorders;
	astar = AStar(graph);
	attackDistanceTraveled = 0;
	attackingVector = Vector2D(0,0);
	directionVector = Vector2D(0,0);
}

void StingRay::Spawn(double x, double y)
{

}

int StingRay::DoDamage(int damage)
{
	int health = Enemy::GetHealth();
	health -= damage;
	if(health < 0) health = 0;
	Enemy::SetHealth(health);
	return health;
}

void StingRay::Kill()
{
	Enemy::SetHealth(0);
	Enemy::SetVisible(false);
}

void StingRay::UpdateState(Vector2D submarinePosition, double speed_scale, int frame_incr)
{
		int state = 0;
		int success = 0;
		Vector2D vec = submarinePosition - position; // get vector between sub and drone
		double angle;// = vec.Angle();
		distance = vec.Length();

		/*std::vector<Node> vertices = astar.getGraph().getVertices();
		int randomIndex = rand() % vertices.size();
		randomVector = vertices[randomIndex].getPosition();
		randomDistance = randomVector.Length();*/
						
		if (ffll_set_value(current_state, state_child, ENEMY_HEALTH, health) == -1)
			cout <<"drone health error";
		if (ffll_set_value(current_state, state_child, PLAYER_HEALTH, 100.0) == -1)
			cout <<"PLAYER_HEALTH error";
		if (ffll_set_value(current_state, state_child, RADIUS, distance)==-1)
			cout <<"RADIUS ERROR";
		
		state = (int)(ffll_get_output_value(current_state,state_child)+0.5); // add 0.5 to round the double to an int		
		Sprite* s = (Sprite*)GetSpritePtr();
		double degrees = 0;
		s->Animate(0,14,frame_incr,true);
		switch( state )
		{
			case ATTACK: // attack				
				ChangeState( ATTACK );				
				Attack(submarinePosition, speed_scale, frame_incr);
				angle = directionVector.Angle();
				
				for (int i = 0; i < 8; i++, degrees += 45.0)
				{
					if (angle >= (degrees - 22.5) && angle <= (degrees + 22.5))
					{			
						s->setRow(i);
						break;
					}
				}				
				break;
			case PATROL: // patrol				
				ChangeState( PATROL );				
				Patrol( speed_scale );	
				if (s->getCurrentFrame()==0)
				{
					if ( attackingVector.x > 0 )
					{
						s->setRow( 5 );
					}
					else if ( attackingVector.x < 0)
					{
						s->setRow( 0 );
					}
				}
				break;

			case DECEASED: // deceased
				ChangeState( DECEASED );
				Deceased();	

			case CHASE: // chase
				ChangeState( CHASE );
				Chase();

		}
}

void StingRay::Chase()
{

}

void StingRay::Attack(Vector2D submarinePosition, double speed_scale, int frame_inc)
{	
	Vector2D subVector = submarinePosition - Vector2D(60,60) - position;
	
	double subDistance = subVector.Length(); // distance to the sub
		
	if ( attackDistanceTraveled == 0)
	{
		// set length to attack speed, and scale it for the FPS
		//directionVector = Vector2D(0,0);
		//directionVector = submarinePosition - position; // get vector between sub and drone
		directionVector = subVector;
		directionVector.Normalize();
		directionVector = directionVector * ATTACK_SPEED * 2 * speed_scale;	
		
		attackDistanceTraveled += directionVector.Length();		
	}	
	else
	{
		attackingVector = directionVector;
		if ( attackDistanceTraveled >= 1500.0)
		{
			attackDistanceTraveled = 0.0;
		}
		else
		{
			attackDistanceTraveled += directionVector.Length();		
		}
	}
	position += attackingVector;
}

void StingRay::Patrol(double speed_scale)
{	
	
	//int randomNodeIndex = 0;
	std::vector<Node> vertices = astar.getGraph().getVertices();
	int randomIndex = rand() % vertices.size();

	if ( path.empty() )
	{
		randomVertexVector = vertices[randomIndex].getPosition();
		randomVector = randomVertexVector - this->position;
	}
	////Vector2D v = vertices[randomIndex].getPosition() - position;
	//double distanceToRandomVertex = randomVertexVector.Length(); // distance to the sub

	
	double randomDistance = randomVector.Length(); // distance to the random node
	double distanceToNextNode = 0;

	Vector2D pathVector, nextVertex;
	//LINESEGMENT s1; // line segment 1 
	//s1.v2 = randomVertexVector;
	//s1.v1 = this->position;

	//foundCollision = false; // reset found collision back to false
	//for(Uint16 i = 0; i < borders.size(); i++)
	//{
	//	for(Uint16 seg = 0; seg < borders[i].size(); seg++)
	//	{
	//		if (s1.intersect(borders[i][seg]))
	//		{
	//			foundCollision = true;
	//			break;
	//		}
	//	}
	//}
	

	/*if(foundCollision)
	{*/
		//find path around nodes
		
		//if(already on path)	 
		if ( !path.empty() )
		{

			//	move towards next node
			
			nextVertex = path[nextPathIndex];							
			pathVector = nextVertex - this->position;		
			
			distanceToNextNode = pathVector.Length();
			pathVector.Normalize();
			patrolVector = pathVector * ATTACK_SPEED * speed_scale;

			if (distanceToNextNode < 5) // if its very close to the node 
			{			
				nextPathIndex++; // go to next node				
			}

			if ( nextPathIndex >= path.size() )
			{
				nextPathIndex = 0;
				path.clear();
			}

		}
		else
		{
			nextPathIndex = 0;

			//	find way to path, resume following path
			astar.CreatePathToPosition(position, randomVertexVector, path);

			if (path.size() > 0)
			{
				nextVertex = path[nextPathIndex];										
			}

			pathVector = nextVertex - this->position;			
			pathVector.Normalize(); 
			patrolVector = pathVector * ATTACK_SPEED * speed_scale;	

		}

	//}
	//else
	//{

	//	path.empty();
	//	nextPathIndex = 0;
	//	// move straight towards sub
	//	randomVector.Normalize();
	//	patrolVector = randomVector * ATTACK_SPEED * speed_scale;	
	//	

	//}

	position += patrolVector;
	// 
	//LINESEGMENT s1; // line segment 1 
	//s1.v2 = randomVertexVector;
	//s1.v1 = position;
	//
	//if (path.empty())
	//{
	//	astar.CreatePathToPosition(position,randomVertexVector,path);
	//	nextPathIndex = 0;
	//}
	//else 
	//{
	//	if ( nextPathIndex >= path.size() )
	//	{
	//		randomVector = randomVertexVector - position; // get vector random node and stingray
	//		randomDistance = attackVector.Length();		
	//		path.clear();
	//		astar.CreatePathToPosition(position,randomVertexVector,path);// recreate the path
	//		if (path.size() > 0)
	//		{
	//			nextPathIndex = 0;
	//		}
	//	}
	//	else
	//	{
	//		list< Vector2D >::iterator it = path.begin();
	//		if (nextPathIndex==0)
	//		{
	//			Vector2D pathVector = (Vector2D)*it;
	//			attackVector = pathVector - position;	
	//			distance = attackVector.Length();	
	//		}
	//		for (Uint32 i = 0; i < nextPathIndex && it != path.end(); it++,i++)
	//		{

	//			Vector2D pathVector = (Vector2D)*it;
	//			attackVector = pathVector - position;	
	//			distance = attackVector.Length();			
	//		}			
	//		if (distance < 5)
	//		{			
	//			nextPathIndex++;						
	//		}
	//		if (distanceToRandomVertex < distance)
	//		{
	//			bool collisionFound = false;
	//			for (vector<SEGMENTLOOP>::iterator it = borders.begin(); it!=borders.end(); it++)
	//			{
	//				SEGMENTLOOP segments = (SEGMENTLOOP)*it;
	//				for (Uint32 i=0; i < segments.size(); i++)
	//				{
	//					if (s1.intersect(segments[i]))
	//					{
	//						collisionFound = true;
	//					}
	//				}
	//			}
	//			if (!collisionFound)
	//			{
	//				attackVector = randomVertexVector;
	//				distance = distanceToRandomVertex;
	//			}
	//		}
	//	}
	//}
	//
	//if( distance > 0) // set speed
	//{
	//	// normalize
	//	attackVector /= distance;			
	//}
	//// set length to attack speed, and scale it for the FPS
	//attackVector = attackVector * ATTACK_SPEED * speed_scale;
	//position+=attackVector;

}

void StingRay:: Deceased()
{
	
}

/********************************************** Jelly Fish *******************************************************/

JellyFish::JellyFish()
{

}

JellyFish:: ~JellyFish()
{

}


/********************************************** FISH *******************************************************/

Fish::Fish()
{
	tracker = new NPCTracker();
	Enemy::LoadSprite("Images/SC_SPRITE_fish.png", 0, 0, 60, 60, 8, 15);
	freeze = false;
}

Fish::Fish(SEGMENTLOOP &fish_path, double enemySpeed)
{
	tracker = new NPCTracker();
	tracker->LoadPath(fish_path, enemySpeed);
	Enemy::LoadSprite("Images/SC_SPRITE_fish.png", 0, 0, 60, 60, 8, 15);
	freeze = false;
}

Fish::~Fish()
{
	if(tracker != NULL) delete tracker;
}

void Fish::Update(double speed_scale, int frame_increment)
{
	if (!freeze)
		tracker->Update(speed_scale);

	// get segment from tracker
	Vector2D localCurrentSeg = tracker->GetCurrentSegment();

	// get angle of segment
	double angle = localCurrentSeg.Angle();
	
	// choose sprite sheet row based on angle
	if (angle >= 337.5 && angle < 22.5)
		image->setRow(0);
	else if (angle >= 22.5 && angle < 67.5)
		image->setRow(1);
	else if (angle >= 67.5 && angle < 112.5)
		image->setRow(2);
	else if (angle >= 112.5 && angle < 157.5)
		image->setRow(3);
	else if (angle >= 157.5 && angle < 202.5)
		image->setRow(4);
	else if (angle >= 202.5 && angle < 247.5)
		image->setRow(5);
	else if (angle >= 247.5 && angle < 292.5)
		image->setRow(6);
	else if (angle >= 292.5 && angle < 337.5)
		image->setRow(7);

	// animate horizontaly Sprite::GetCurrentFrame() based on frame_increment
	image->Animate(0, 14, frame_increment, true);                    
}

void Fish::Draw(SDL_Surface *screen, int offset_x, int offset_y)
{
	Enemy::position = tracker->GetPosition();
	Enemy::Draw(screen, offset_x, offset_y);
}

void Fish::Freeze()
{
	freeze = true;
}

/********************************************** Jelly Fish *******************************************************/


Mine::Mine(double x, double y)
{
	this->position = Vector2D(x, y);
	
	Enemy::LoadSprite("Images/SC_ART_Minespritesheet.png", (int) x, (int) y, 512, 512, 1, 12);
	
	state = MINE_STABLE;
}

int Mine::Update(Vector2D subPos, int frame_increment, bool mineGotShot)
{
	
	if ( state == -1 )
		return state;

	// check sprite collision by pixel									
						
	Vector2D v = subPos - image->getCenterPosition();
					
	double radius = v.Length();
	int frame = image->getCurrentFrame();
	switch(state)
	{
	case MINE_STABLE:
		if(radius < 200 || mineGotShot)
		{
			Enemy::SetHealth(0); //destroy mine		
			
			state = MINE_START_EXPLOSION;			
			image->Animate ( 0, 11, frame_increment, false );
		}
		//else if ( mineGotShot == true)
		//{
		//	
		//	Enemy::SetHealth(0); //destroy mine		
		//	
		//	state = MINE_START_EXPLOSION;			
		//	image->Animate ( 0, 11, frame_increment, false );
		//	
		//}
		break;
	case MINE_START_EXPLOSION:
		state = MINE_EXPLODING;
		image->Animate ( 0, 11, frame_increment, false );
		break;
	case MINE_EXPLODING:
		image->Animate ( 0, 11, frame_increment, false );
		if (image->getCurrentFrame() >= 11)
			state = MINE_DEAD;
		break;
	case MINE_DEAD:
		// do nothing, there is no image when mine is dead
		break;
	}
	return state;
}

Mine::~Mine()
{

}

void Mine::Kill()
{
	Enemy::SetHealth(0);
	Enemy::SetVisible(false);
}