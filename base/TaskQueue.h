#ifndef TASKQUEUE_H
#define TASKQUEUE_H

#include <queue>
#include "Task.h"

using namespace std;

class TaskQueue
{
private:
  queue<Task> tasks;
public:
  void addTask(const Task& task);
  bool isEmpty() const;
  Task getNextTask();
};

#endif // TASKQUEUE_H