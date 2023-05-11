/*******************************************************************************

Coded By: Nicolas Jinchereau
Last Updated: Oct 24th 2010

Vector2D class: A limited implementation of a 2D Vector made specically for the
EdgeMap and Collider classes.

*******************************************************************************/

#ifndef INC_VECTOR2D_H
#define INC_VECTOR2D_H

#include <math.h>

struct Vector2D
{
	double x, y;
	Vector2D(){}
	Vector2D(double _x, double _y) : x(_x), y(_y){}

	double getX() const 
	{
		return x; 
	}
	double getY() const 
	{
		return y; 
	}

	void setX(double x_) { this->x = x_; }
	void setY(double y_) { this->y = y_; }

	//Vector2D& operator=(const Vector2D &vec)
	//{
	//	x = vec.y;
	//	y = vec.x;
	//	return *this;
	//}

	Vector2D operator+(Vector2D &vec)
	{
		return Vector2D(x + vec.x, y + vec.y);
	}
	Vector2D operator-(Vector2D &vec)
	{
		return Vector2D(x - vec.x, y - vec.y);
	}
	Vector2D operator*(double scalar)
	{
		return Vector2D(x * scalar, y * scalar);
	}
	Vector2D operator/(double scalar)
	{
		return Vector2D(x / scalar, y / scalar);
	}
	Vector2D& operator+=(Vector2D &vec)
	{
		x += vec.x;
		y += vec.y;
		return *this;
	}
	Vector2D& operator-=(Vector2D &vec)
	{
		x -= vec.x;
		y -= vec.y;
		return *this;
	}
	Vector2D& operator*=(double scalar)
	{
		x *= scalar;
		y *= scalar;
		return *this;
	}
	Vector2D& operator/=(double scalar)
	{
		x /= scalar;
		y /= scalar;
		return *this;
	}

	double operator*(Vector2D &vec)
	{
		return x * vec.x + y * vec.y;
	}
	bool operator==(Vector2D &vec)
	{
		return (x == vec.x && y == vec.y);
	}
	bool operator!=(Vector2D &vec)
	{
		return (x != vec.x || y != vec.y);
	}
	Vector2D Perp()
	{
		return Vector2D(y, -x);
	}
	double Distance(Vector2D &vec)
	{
		Vector2D dvec(vec.x - x, vec.y - y);
		return sqrt(dvec.x*dvec.x + dvec.y*dvec.y);
	}
	double DistanceSq(Vector2D &vec)
	{
		Vector2D dvec(vec.x - x, vec.y - y);
		return dvec.x*dvec.x + dvec.y*dvec.y;
	}
	double Length()
	{
		return sqrt(x*x + y*y);
	}
	double LengthSq()
	{
		return x*x + y*y;
	}
	double Det(Vector2D &vec)
	{
		return x * vec.y - vec.x * y;
	}
	bool Equals(Vector2D &vec)
	{
		return (x == vec.x && y == vec.y);
	}

	// normalize vector , doesn't return or save the length
	void Normalize()
	{
		double length = sqrt(x*x + y*y);
		if(length != 0)
		{
			x /= length;
			y /= length;
		}
	}

	void Reverse()
	{
		x = -x;
		y = -y;
	}

	double Angle() // returns in degrees
	{		
		double angle = (180.0 / 3.1415926) * atan2(-y, x);
		if(angle < 0) angle += 360;
		return angle;
	}

	
};

#endif /* INC_VECTOR2D_H */