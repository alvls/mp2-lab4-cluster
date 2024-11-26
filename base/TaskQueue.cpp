#include "TaskQueue.h"
#include <stdexcept>

using namespace std;

void TaskQueue::addTask(const Task& task)
{
  tasks.push(task);
}

bool TaskQueue::isEmpty() const
{
  return tasks.empty();
}

Task TaskQueue::getNextTask()
{
  if (!tasks.empty())
  {
    Task task = tasks.front();
    tasks.pop();
    return task;
  }
  throw runtime_error("Очередь пуста");
}