#include <ctime>
#include <numeric>
#include <glad/glad.h>
#include <stb_image_write.h>
#include "Console.h"

extern int width, height;

void Screenshot()
{
	auto pixels = new unsigned char[3 * width * height];
	glPixelStorei(GL_PACK_ALIGNMENT, 1);
	glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels);
	stbi_flip_vertically_on_write(1);
	char filename[128];
	auto now = time(NULL);
	tm gm {};
	localtime_s(&gm, &now);
	std::strftime(filename, 128, "%Y%m%d_%H%M%S.png", &gm);
	stbi_write_png(filename, width, height, 3, pixels, width * 3);
	delete[] pixels;
	conprint(0, "Screenshot taken: {}", filename);
}

float MoveTowards(float current, float target, float max)
{
	float diff = target - current;
	if (glm::abs(diff) <= max)
		return target;
	return current + glm::sign(diff) * max;
}

glm::vec2 MoveTowards(glm::vec2 current, glm::vec2 target, float max)
{
	float toX = target.x - current.x;
	float toY = target.y - current.y;

	float sqDist = toX * toX + toY * toY;

	if (sqDist == 0 || (max >= 0 && sqDist <= max * max))
		return target;

	float dist = (float)glm::sqrt(sqDist);

	return
	{
		current.x + toX / dist * max,
		current.y + toY / dist * max
	};
}

glm::vec3 MoveTowards(glm::vec3 current, glm::vec3 target, float max)
{
	float toX = target.x - current.x;
	float toY = target.y - current.y;
	float toZ = target.z - current.z;

	float sqdist = toX * toX + toY * toY + toZ * toZ;

	if (sqdist == 0 || (max >= 0 && sqdist <= max * max))
		return target;

	float dist = (float)glm::sqrt(sqdist);

	return{
		current.x + toX / dist * max,
		current.y + toY / dist * max,
		current.z + toZ / dist * max
	};
}

float Angle(float current, float target)
{
	float tmc = target - current;
	float delta = glm::clamp(tmc - glm::floor(tmc / 360.0f) * 360.0f, 0.0f, 360.0f);
	if (delta > 180.0f)
		delta -= 360.0f;
	return delta;
}

float Angle(glm::vec2 from, glm::vec2 to)
{
	float constexpr epsilon = 1e-15f;

	float fromMag = from.x * from.x + from.y * from.y;
	float toMag = to.x * to.x + to.y * to.y;
	float denominator = fromMag * toMag;
	if (denominator < epsilon * epsilon)
		return 0.0f;

	denominator = (float)glm::sqrt(denominator);

	float dot = glm::clamp(glm::dot(from, to) / denominator, -1.0f, 1.0f);
	return (float)glm::degrees(glm::acos(dot));
}

float Angle(glm::vec3 from, glm::vec3 to)
{
	float constexpr epsilon = 1e-15f;

	float fromMag = from.x * from.x + from.y * from.y + from.z * from.z;
	float toMag = to.x * to.x + to.y * to.y + to.z * to.z;
	float denominator = (float)glm::sqrt(fromMag * toMag);
	if (denominator < epsilon)
		return 0.0f;

	float dot = glm::clamp(glm::dot(from, to) / denominator, -1.0f, 1.0f);
	return (float)glm::degrees(glm::acos(dot));
}

float MoveTowardsAngle(float current, float target, float max)
{
	float delta = Angle(current, target);
	if (-max < delta && delta < max)
		return target;
	target = current + delta;
	return MoveTowards(current, target, max);
}
