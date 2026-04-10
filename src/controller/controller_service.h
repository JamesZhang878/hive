#ifndef CONTROLLER_SERVICE_H
#define CONTROLLER_SERVICE_H

#include <grpcpp/ext/proto_server_reflection_plugin.h>
#include <grpcpp/grpcpp.h>
#include <grpcpp/health_check_service_interface.h>

#include <set>
#include <unordered_map>

#include "control_plane.grpc.pb.h"
#include <grpcpp/grpcpp.h>

using std::set;
using std::unordered_map;

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;

using hive::Lifecycle;
using hive::RegRequest;
using hive::RegResult;

struct Node {
  int id;
  int cpu;
  int gpu;
  int memory;
  set<int> *adj_node_ids;
};

class LifecycleService final : public Lifecycle::Service {
  Status RegisterNode(ServerContext *ctx, const RegRequest *req,
                      RegResult *resp) override;
};

#endif // CONTROLLER_SERVICE_H
