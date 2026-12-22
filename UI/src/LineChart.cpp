#include "pch.h"
#include "LineChart.h"
#include "widgets/Label.h"

LineChartPtr LineChart() {
	return std::make_unique<internal::LineChart>();
}

internal::LineChart::LineChart() : Branch() {
	internal::LineChart::lineVertices = VertexArray(sf::PrimitiveType::LineStrip, 3);
	setPreDrawNeededTrue();

	LabelPtr title = ::Label("title");
	title->setColour(backgroundColour);
	title->setTextJustification(TextJustification::CENTER);
	children.push_back(move(title));//title is the first child in the children array
}

void internal::LineChart::calcPositions() {
	//set the positions of the axis lines
	lineVertices[0].position = Vector2f(origin.x + margin, origin.y + margin);//top left
	lineVertices[1].position = Vector2f(origin.x + margin, origin.y - margin + getSize().y);//bottom left
	lineVertices[2].position = Vector2f(origin.x + getSize().x - margin, origin.y - margin + getSize().y);//bottom right
	//set the colour
	lineVertices[0].color = lineColour;
	lineVertices[1].color = lineColour;
	lineVertices[2].color = lineColour;
	//set position of the title
	Label* title = static_cast<Label*>(children[0].get());
	title->setSize(Vector2f(getSize().x / 2, margin - 5));
	title->setOrigin(Vector2f(origin.x + getSize().x / 2 - title->getSize().x / 2, origin.y + 5));
	//for each subsequent label child set the position and text to be the axis numbers. Add new labels if needed
	int childIndex = 1;
	//x axis numbers first
	int xValue = xLow;
	int nXlabels = (getSize().x - 2 * margin) / pixelsBetweenNumbers - 1;
	float xValIncrement = (xHigh - xLow) / nXlabels;
	int labelNumber = 0;
	for (int xPosition = getOrigin().x + margin; xPosition + pixelsBetweenNumbers < getOrigin().x + getSize().x; xPosition += pixelsBetweenNumbers)
	{
		if (childIndex >= children.size())
		{
			LabelPtr newLabel = ::Label(std::to_string(xValue));
			newLabel->setColour(Color::Transparent);
			newLabel->setTextJustification(TextJustification::CENTER);
			children.push_back(move(newLabel));
		}
		Label* label = static_cast<Label*>(children[childIndex].get());
		label->setText(std::to_string(xValue));
		label->setSize(Vector2f(pixelsBetweenNumbers, margin - 5));
		label->setOrigin(Vector2f(xPosition - pixelsBetweenNumbers / 2, origin.y - margin + getSize().y + 5));
		childIndex++;
		xValue += xValIncrement;
	}
	//y axis numbers next
	int yValue = yLow;
	float bottomY = origin.y - margin + getSize().y;
	int nYlabels = (bottomY - origin.y - margin) / pixelsBetweenNumbers - 1;
	float yValIncrement = (yHigh - yLow) / nYlabels;
	labelNumber = 0;
	for (int yPosition = bottomY; yPosition > getOrigin().y + margin; yPosition -= pixelsBetweenNumbers)
	{
		if (childIndex >= children.size())
		{
			LabelPtr newLabel = ::Label(std::to_string(yValue));
			newLabel->setColour(Color::Transparent);
			newLabel->setTextJustification(TextJustification::RIGHT);
			children.push_back(move(newLabel));
		}
		Label* label = static_cast<Label*>(children[childIndex].get());
		label->setText(std::to_string(yValue));
		label->setSize(Vector2f(margin - 5, pixelsBetweenNumbers));
		label->setOrigin(Vector2f(origin.x + 4, yPosition));
		childIndex++;
		yValue += yValIncrement;
	}

	//remove any extra labels that are not needed
	while (childIndex < children.size())
	{
		children.pop_back();
	}
}

void internal::LineChart::preDraw() {
	//draw the background
	VertexArray clearVertices(sf::PrimitiveType::Triangles, 6);
	//first triangle
	clearVertices[0].position = origin;
	clearVertices[1].position = Vector2f(origin.x, antiOrigin.y);
	clearVertices[2].position = Vector2f(antiOrigin.x, origin.y);
	//second triangle
	clearVertices[3].position = Vector2f(antiOrigin.x, origin.y);
	clearVertices[4].position = Vector2f(origin.x, antiOrigin.y);
	clearVertices[5].position = Vector2f(antiOrigin.x, antiOrigin.y);
	//set the colour
	clearVertices[0].color = backgroundColour;
	clearVertices[1].color = backgroundColour;
	clearVertices[2].color = backgroundColour;
	clearVertices[3].color = backgroundColour;
	clearVertices[4].color = backgroundColour;
	clearVertices[5].color = backgroundColour;
	screenTexture->draw(clearVertices);

	Branch::preDraw();
	RenderStates states;
	states.blendMode = sf::BlendAlpha;
	screenTexture->draw(lineVertices, states);
}

internal::LineChart& internal::LineChart::setYLow(float yLow) {
	this->yLow = yLow;
	return *this;
}

internal::LineChart& internal::LineChart::setYHigh(float yHigh) {
	this->yHigh = yHigh;
	return *this;
}

internal::LineChart& internal::LineChart::setXLow(float xLow) {
	this->xLow = xLow;
	return *this;
}

internal::LineChart& internal::LineChart::setXHigh(float xHigh) {
	this->xHigh = xHigh;
	return *this;
}

internal::LineChart& internal::LineChart::setTitle(string title) {
	Label* titleLabel = static_cast<Label*>(children[0].get());
	titleLabel->setText(title);
	return *this;
}
