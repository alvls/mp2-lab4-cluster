#ifndef CLUSTER_H
#define CLUSTER_H

class Cluster
{
private:
  int totalNodes;
  int busyNodes;
public:
  Cluster(int nodes);
  bool canAllocate(int nodes);
  void allocateNodes(int nodes);
  void releaseNodes(int nodes);
  int getBusyNodes() const;
  int getTotalNodes() const;
};

#endif // CLUSTER_H