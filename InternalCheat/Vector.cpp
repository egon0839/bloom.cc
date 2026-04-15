#include "Vector.h"

bool Vector3::ToScreen(float matrix[16], int screenW, int screenH, Vector3& out) {
    float z = matrix[12] * x + matrix[13] * y + matrix[14] * z + matrix[15];
    
    if (z < 0.001f) return false;
    
    float invZ = 1.0f / z;
    
    float xPos = matrix[0] * x + matrix[1] * y + matrix[2] * z + matrix[3];
    float yPos = matrix[4] * x + matrix[5] * y + matrix[6] * z + matrix[7];
    
    out.x = (screenW / 2) + (screenW / 2) * xPos * invZ;
    out.y = (screenH / 2) - (screenH / 2) * yPos * invZ;
    out.z = z > 0 ? 1 : 0;
    
    return true;
}
