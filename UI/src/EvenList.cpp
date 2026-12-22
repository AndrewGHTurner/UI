#include "pch.h"
#include "layouts/EvenList.h"

//PLAN FOR VERTICAL/HORIZONTAL SCROLLABLE LIST VIEW
/*
each widget has an origin and a size.
the list view will contain a list of widgets and a list of widgets currently in view.
only the widgets currently in view will update the vertex array. The others will have their vertices zeroed.
on scroll the list viewer will check if there is space for another widget. If there is then it will get another one from it's
list and place it into the widget's in view list.
the widgets in view will have a scroll offset

ALTERNATIVELY
the scroller could maintain a virtual position for each widget and check if the widget is in view when renderring?
*/

internal::EvenList::EvenList() :
	LinearListFluent() {
}
internal::EvenList::EvenList(Vector2f origin, Vector2f siz) :
	LinearListFluent(origin, siz) {
}



internal::EvenList& internal::EvenList::setChildSize(int size)
{
	childSize = size;
	notifyRecalcNeeded();
	return *this;
}

void internal::EvenList::calcPositions()
{
	float Y = this->origin.y + elementMargin;
	float X = this->origin.x + elementMargin;
	float pixelsPerWidget = this->childSize;
	//count visible children
	int visibleChildren = 0;
	for (const unique_ptr<TreeNode>& box : children)
	{
		if (box->isVisible())
		{
			visibleChildren++;
		}
	}
	if (isVertical())
	{
		if (pixelsPerWidget == -1)//calculate pixels per widget based on layout size
		{
			pixelsPerWidget = static_cast<float>(this->size.y) / visibleChildren;
		}

		Vector2f childSize((int)this->size.x - (2 * elementMargin), pixelsPerWidget - (elementMargin));

		for (unique_ptr<TreeNode>& box : children)
		{
			if (!box->isVisible())
			{
				continue;
			}
			Vector2f childOrigin(X, Y);

			box->setOrigin(childOrigin);
			box->setSize(childSize);
			//Y += MIN_WIDGET_HEIGHT;
			Y += pixelsPerWidget;
			if (box->hasText)
			{
				box->notifyTextChanged(true);
			}
		}
		if (pixelsPerWidget != -1)//set the size of the layout
		{
			setSize(Vector2f(this->size.x, (pixelsPerWidget * visibleChildren)));
		}

	}
	else//if horizontal
	{
		if (pixelsPerWidget == -1)//calculate pixels per widget based on layout size
		{
			pixelsPerWidget = static_cast<float>(this->size.x) / visibleChildren;
		}
		Vector2f childSize(pixelsPerWidget - (elementMargin), (int)this->size.y - (2 * elementMargin));
		for (unique_ptr<TreeNode>& box : children)
		{
			if (!box->isVisible())
			{
				continue;
			}
			Vector2f childOrigin(X, Y);
			box->setOrigin(childOrigin);
			box->setSize(childSize);
			X += pixelsPerWidget;
			if (box->hasText)
			{
				box->notifyTextChanged(true);
			}
		}
	}
	setRecalcNeededFalse();
}

UI_API EvenListPtr EvenList()
{
	return std::make_unique<internal::EvenList>();
}

