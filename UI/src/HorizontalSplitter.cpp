#include "pch.h"
#include "layouts/HorizontalSplitter.h"
#include "UI.h"
#include <SFML/Window.hpp>

internal::HorizontalSplitter::HorizontalSplitter(Vector2f origin, Vector2f siz) : Branch(origin, siz) {
}
internal::HorizontalSplitter::HorizontalSplitter() : Branch() {

}

void internal::HorizontalSplitter::add(unique_ptr<TreeNode> child, int proportion)
{
	//child->parentNode = this;
	//child->notifyRecalcNeeded();
	if (children.size() == 0) {
		this->add(move(child));
	}
	else
	{
		//add a splitter handle before adding the new child
		addHandle();
		this->add(move(child));
	}
	
	proportions.resize(children.size(), 0);//make sure that the proportions vector length matches the child vector length
	proportions.back() = proportion;
	totalProportion += proportion;
}

void internal::HorizontalSplitter::add(Facade& child, int proportion)
{
	if (children.size() == 0) {
		this->add(child);
	}
	else
	{
		//add a splitter handle before adding the new child
		addHandle();
		this->add(child);
	}

	proportions.resize(children.size(), 0);//make sure that the proportions vector length matches the child vector length
	proportions.back() = proportion;
	totalProportion += proportion;
	
}

/**
* @note could factor this algorithm out as horizontal splitter also uses it
*/
void internal::HorizontalSplitter::calcPositions()
{
	int totalHandleWidth = (children.size() / 2) * handleWidth;
	float totalChildWidth = size.x - totalHandleWidth;
	float childXCoord = origin.x;
	for (int c = 0; c < children.size(); c++)
	{
		if (c % 2 == 1) // if the index is odd, it's a handle
		{
			Vector2f childOrigin(childXCoord, origin.y);
			Vector2f childSize(handleWidth, size.y);
			children[c]->setOrigin(childOrigin);
			children[c]->setSize(childSize);
			childXCoord += handleWidth;
			continue; // skip to the next iteration
		}
		else {//if it is a user provided TreeNode
			unique_ptr<TreeNode>& child = children[c];
			Vector2f childOrigin(childXCoord, origin.y);
			float childWidthProportion = static_cast<float>(proportions[c]) / static_cast<float>(totalProportion);
			Vector2f childSize(childWidthProportion * totalChildWidth, size.y);
			child->setOrigin(childOrigin);
			child->setSize(childSize);
			childXCoord += childSize.x;
		}
	}
	//run on drag lambdas
	for (function<void()>& lambda : onDragLambdas) {
		lambda();
	}
}



void internal::HorizontalSplitter::addHandle()
{
	unique_ptr<TreeNode> handle = handleBuilder();
	UI* ui = UI::getInstance();
	//register hover enter lambda to change the mouse cursor
	ui->addHoverEnterLambda([](EventData d) {
		const auto cursor = sf::Cursor::createFromSystem(sf::Cursor::Type::SizeHorizontal).value();
		UI::getInstance()->window.setMouseCursor(cursor);
		}, handle->id);

	//register hover leave lambda to change the mouse cursor back to default
	
	int hoverExitLambdaID = ui->addHoverExitLambda([](EventData d) {
		const auto cursor = sf::Cursor::createFromSystem(sf::Cursor::Type::Arrow).value();
		UI::getInstance()->window.setMouseCursor(cursor);
		}, handle->id);

	//register lambdas to make it draggable
	
	int handleIndex = children.size();//the handle hasn't yet been added to children so no need to subtract 1
	ui->addLeftDown([handlePtr = handle.get(), hoverExitLambdaID, this, handleIndex](EventData d) mutable//mutable allows you to change the copy of hoverExitLambdaID integer
	{
		UI* ui = UI::getInstance();
		//remove the old drag exit lambda so it doesn't change the mouse cursor back to a pointer while dragging
		ui->removeHoverExitLambda(handlePtr->id ,hoverExitLambdaID);
		
		//add the drag lambda ... this is the lambda that will move the splitter handles
		dragLambdaID = ui->addMouseMovementLambda([handleIndex, this](EventData d) {
			int mouseX = d.mousePosition.x + ( handleWidth / 2);
			int leftMostX = children[handleIndex - 1].get()->getOrigin().x;
			int rightMostX = children[handleIndex + 1].get()->getAntiOrigin().x;
			int totalXRange = rightMostX - leftMostX;
			float totalProportion = proportions[handleIndex - 1] + proportions[handleIndex + 1];
			float n = mouseX - leftMostX;
			if (n < 0) {
				n = 0;
			}
			if (mouseX > rightMostX) {
				n = totalXRange;
			}
			float leftProp = n / totalXRange;
			float leftProportion = leftProp * totalProportion;
			if (leftProportion < 0) {
				leftProportion = 0;
			}
			float rightProportion = (1 - leftProp) * totalProportion;
			if (rightProportion < 0) {
				rightProportion = 0;
			}

			proportions[handleIndex - 1] = leftProportion;
			proportions[handleIndex + 1] = rightProportion;
			notifyRecalcNeeded();
			});

		//add the release lambda ... this lambda will remove the drag lambda and itself	and reinstate the hover exit lambda
		releaseLambdaID = ui->addLeftUp([this, handlePtr, &hoverExitLambdaID](EventData d)
			{
				UI* ui = UI::getInstance();
				//remove the drag lambda
				ui->removeMouseMovementLambda(dragLambdaID);

				//change the cursor back to an arrow
				const auto cursor = sf::Cursor::createFromSystem(sf::Cursor::Type::Arrow).value();
				UI::getInstance()->window.setMouseCursor(cursor);
				//reinstate the hover exit lambda
				hoverExitLambdaID = ui->addHoverExitLambda([](EventData d) {
					const auto cursor = sf::Cursor::createFromSystem(sf::Cursor::Type::Arrow).value();
					UI::getInstance()->window.setMouseCursor(cursor);
					}, handlePtr->id);
				//remove this release lambda ... itself
				ui->removeLeftUp(releaseLambdaID);

			});
	}, handle->id);





	//add the handle to the end of the children vector
	children.push_back(move(handle));
}

void internal::HorizontalSplitter::onDrag(function<void()> lambda)
{
	onDragLambdas.push_back(lambda);
}

UI_API HorizontalSplitterPtr HorizontalSplitter() {
	return make_unique<internal::HorizontalSplitter>();
}

UI_API HorizontalSplitterPtr HorizontalSplitter(Vector2f origin, Vector2f siz) {
	return make_unique<internal::HorizontalSplitter>(origin, siz);
}