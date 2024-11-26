#include "Cluster.h"
#include <algorithm>

using namespace std;

Cluster::Cluster(int nodes) : totalNodes(nodes), busyNodes(0) {}

bool Cluster::canAllocate(int nodes)
{
  return (busyNodes + nodes <= totalNodes);
}

void Cluster::allocateNodes(int nodes)
{
  if (canAllocate(nodes))
    busyNodes += nodes;
}

void Cluster::releaseNodes(int nodes)
{
  busyNodes = max(0, busyNodes - nodes);
}

int Cluster::getBusyNodes() const
{
  return busyNodes;
}

int Cluster::getTotalNodes() const
{
  return totalNodes;
}