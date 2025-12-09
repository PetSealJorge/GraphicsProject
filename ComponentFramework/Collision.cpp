#include "COllision.h"

bool COLLISION::SphereSphereCollisionDetected(const Body* body1, const Body* body2) {

	float distance = VMath::distance(body1->pos, body2->pos);


	if (distance < body1->radius + body2->radius) {
		return true;

		Vec3 normal = VMath::normalize(body1->vel - body2->vel);
		if (VMath::dot((body1->vel - body2->vel), normal) < 0) {
			return false;
		}
	}

	return false; 
}

void COLLISION::SphereSphereCollisionResponse(Body* body1, Body* body2) {
	
    	Vec3 plane(0, 0, 1);
	    Vec3 planeNormal = VMath::normalize(plane);
		
		// Step 1
		// Find the collision normal vector
		// Vector goes from one centre to the other (normalize it after you're done)
		// Vec3 normal = ...
		//Vec3 collisionNormal = VMath::normalize(body1->vel);
		Vec3 collisionNormal = VMath::normalize(body2->pos - body1->pos);
		
		// Step 2
		// Follow Umer's scribbles on the assignment doc (page 8) 
		// TODO for ME		
		float velRelativeAlongNormal = VMath::dot((body1->vel - body2->vel), collisionNormal); // -body1->mass * body1->vel.x - body1->vel.y;
		float epsilon = 1; //coefficient of restitution - set to whatever I like. = How much the objects bounce
		float J = -(1 + epsilon) * velRelativeAlongNormal / (1/body1->mass + 1/body2->mass); //1.0f; // Code up the J equation: J = (-(1 + epsilon) * velRelative) / 1/massA + 1/massB

		//Umer may have messed up the + or - below; So experiment with it;
		body1->vel = body1->vel + ((J * collisionNormal) / body1->mass);
		body2->vel = -body1->vel - ((J * collisionNormal) / body2->mass);

		// Immediately change velocities
		// These are just example values for now
		//body1->vel += collisionNormal * J;
		//body2->vel += collisionNormal * J;

		//float v1Mag = VMath::mag(body1->vel); // |V|
		//float v2Mag = VMath::mag(body2->vel);

		//float v1AngularMag = VMath::mag(body1->angularVel); // |w|
		//float v2AngularMag = VMath::mag(body2->angularVel);

		//Vec3 v1AngularNorm = VMath::normalize(body1->angularVel); // w^





		// Immediately change velocities
		// These are just example values for now
		//body1->vel += collisionNormal * J;
		//body2->vel += collisionNormal * J;

		//body1->angularVel = ((VMath::mag(body1->vel) / body1->radius) * VMath::cross(collisionNormal, VMath::normalize(body1->vel)));
		//body2->angularVel = ((VMath::mag(body2->vel) / body2->radius) * VMath::cross(collisionNormal, VMath::normalize(body2->vel)));

		// v = linear vel; w = angularVel; r = radius;
		// v = wr
		// |w| = |v| / r

		// w-> = |w| x w^
		//     = (|v| / r) * (N^ * V^)

		/*body1->vel = (v1Mag / body1->radius) * VMath::cross(planeNormal, v1AngularNorm);*/

	//}


	//}
}