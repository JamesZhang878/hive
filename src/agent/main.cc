#include <grpcpp/grpcpp.h>

#include "absl/flags/flag.h"
#include "absl/flags/parse.h"
#include "absl/strings/numbers.h"
#include "absl/strings/str_split.h"

#include "control_plane.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;

using hive::Lifecycle;
using hive::Node;
using hive::RegRequest;
using hive::RegResult;

ABSL_FLAG(std::string, target, "localhost:50051", "Server address");
ABSL_FLAG(int, id, 0, "node id");
ABSL_FLAG(int, cpu, 4, "node cpu (cores)");
ABSL_FLAG(int, gpu, 4, "node gpu (cores)");
ABSL_FLAG(int, memory, 8, "node memory (gb)");
ABSL_FLAG(std::string, ids, "", "Comma-separated list of int IDs");

class AgentClient {
public:
  AgentClient(std::shared_ptr<Channel> channel)
      : stub_(Lifecycle::NewStub(channel)) {}
  
  std::string RegisterNode(RegRequest req) {
    RegResult res;
    ClientContext ctx;

    Status status = stub_->RegisterNode(&ctx, req, &res);

    if (status.ok() && res.node_registered()) {
      return "Node " + std::to_string(req.node_to_register().id()) + " registered successfully";
    } else {
      return "Node " + std::to_string(req.node_to_register().id()) + " registration failed";
    }
  }

private:
  std::unique_ptr<Lifecycle::Stub> stub_;
};

int main(int argc, char *argv[]) {
  absl::ParseCommandLine(argc, argv);

  RegRequest req;
  Node *node = req.mutable_node_to_register();
  node->set_id(absl::GetFlag(FLAGS_id));
  node->set_cpu(absl::GetFlag(FLAGS_cpu));
  node->set_gpu(absl::GetFlag(FLAGS_gpu));
  node->set_memory(absl::GetFlag(FLAGS_memory));
   for (absl::string_view adj_node_id :
       absl::StrSplit(absl::GetFlag(FLAGS_ids), ',', absl::SkipEmpty())) {
    int parsed_id;
    if (absl::SimpleAtoi(adj_node_id, &parsed_id)) {
      node->add_adjacent_node_ids(parsed_id);
    }
  };

  std::string target_str = absl::GetFlag(FLAGS_target);
  AgentClient agent(grpc::CreateChannel(target_str, grpc::InsecureChannelCredentials()));
  std::string res = agent.RegisterNode(req);
  std::cout << "Agent received response: " << res << std::endl;

  return 0;
}