#pragma once

class Scene
{
public:
	virtual void update(float dT) = 0;
	virtual void start() = 0;
	virtual void stop() = 0;
	virtual void shuffle() = 0;
	virtual void reset() = 0;
	virtual void setActive(bool flag) = 0;
	virtual ~Scene() = default;
};

