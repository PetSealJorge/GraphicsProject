#pragma once
#include "Body.h" 
#include <QMath.h>

// Read book called "Beautiful C++: 30 Core Guidelines for Writing Clean, Safe, and Fast Code"

namespace COLLISION {
	bool SphereSphereCollisionDetected(const Body* body1, const Body* body2);
		
	void SphereSphereCollisionResponse(Body* body1, Body* body2);
}