#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/csma-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"
#include "ns3/flow-monitor-module.h"
#include "ns3/ipv4-global-routing-helper.h"
#include "ns3/netanim-module.h"

using namespace ns3;

static void Label(NodeContainer nodes, const std::string& base) {
  for (uint32_t i = 0; i < nodes.GetN(); ++i) {
    std::ostringstream os;
    os << base << (i+1);
    AnimationInterface::SetConstantPosition(nodes.Get(i), 0, 0); // will move later
  }
}

int main(int argc, char* argv[]) {
  Time::SetResolution(Time::NS);
  LogComponentEnable("UdpEchoClientApplication", LOG_LEVEL_INFO);
  LogComponentEnable("UdpEchoServerApplication", LOG_LEVEL_INFO);

  // ----------- Topology plan -----------
  // Each site has a LAN (CSMA) with a gateway to the Core (P2P)
  // Home:  2 hosts + GW
  // Office:2 hosts + GW
  // Univ:  2 hosts + GW
  // IoT:   2 hosts + GW
  // Core router connects to all site gateways

  // Core
  Ptr<Node> core = CreateObject<Node>();

  // Sites
  NodeContainer homeHosts; homeHosts.Create(2);
  Ptr<Node> homeGw = CreateObject<Node>();

  NodeContainer officeHosts; officeHosts.Create(2);
  Ptr<Node> officeGw = CreateObject<Node>();

  NodeContainer uniHosts; uniHosts.Create(2);
  Ptr<Node> uniGw = CreateObject<Node>();

  NodeContainer iotHosts; iotHosts.Create(2);
  Ptr<Node> iotGw = CreateObject<Node>();

  // // Install internet stack
  // InternetStackHelper stack;
  // stack.Install(core);
  // stack.Install(homeGw);   stack.Install(homeHosts);
  // stack.Install(officeGw); stack.Install(officeHosts);
  // stack.Install(uniGw);    stack.Install(uniHosts);
  // stack.Install(iotGw);    stack.Install(iotHosts);

  // Helpers
  // CsmaHelper csma;
  // csma.SetChannelAttribute("DataRate", DataRateValue(DataRate("1000Mbps")));
  // csma.SetChannelAttribute("Delay", TimeValue(MilliSeconds(0.5)));

  // PointToPointHelper p2p;
  // p2p.SetDeviceAttribute("DataRate", StringValue("20Mbps"));
  // p2p.SetChannelAttribute("Delay", StringValue("1ms"));

  // Install internet stack
  InternetStackHelper stack;
  stack.Install(core);
  stack.Install(homeGw);   stack.Install(homeHosts);
  stack.Install(officeGw); stack.Install(officeHosts);
  stack.Install(uniGw);    stack.Install(uniHosts);
  stack.Install(iotGw);    stack.Install(iotHosts);

  // Helpers
  CsmaHelper csma;
  csma.SetChannelAttribute("DataRate", DataRateValue(DataRate("100Mbps")));
  csma.SetChannelAttribute("Delay", TimeValue(MilliSeconds(0.5)));

  PointToPointHelper p2p;
  p2p.SetDeviceAttribute("DataRate", StringValue("50Mbps"));
  p2p.SetChannelAttribute("Delay", StringValue("2ms"));


  // Install internet stack
  // InternetStackHelper stack;
  // stack.Install(core);
  // stack.Install(homeGw);   stack.Install(homeHosts);
  // stack.Install(officeGw); stack.Install(officeHosts);
  // stack.Install(uniGw);    stack.Install(uniHosts);
  // stack.Install(iotGw);    stack.Install(iotHosts);

  //  Helpers
  // CsmaHelper csma;
  // csma.SetChannelAttribute("DataRate", DataRateValue(DataRate("500Mbps")));
  // csma.SetChannelAttribute("Delay", TimeValue(MilliSeconds(0.6)));

  // PointToPointHelper p2p;
  // p2p.SetDeviceAttribute("DataRate", StringValue("50Mbps"));
  // p2p.SetChannelAttribute("Delay", StringValue("3ms"));

  // ---- Build LANs (CSMA) ----
  // Home LAN
  NodeContainer homeLan;
  homeLan.Add(homeGw); homeLan.Add(homeHosts);
  NetDeviceContainer homeLanDevs = csma.Install(homeLan);

  // Office LAN
  NodeContainer officeLan;
  officeLan.Add(officeGw); officeLan.Add(officeHosts);
  NetDeviceContainer officeLanDevs = csma.Install(officeLan);

  // University LAN
  NodeContainer uniLan;
  uniLan.Add(uniGw); uniLan.Add(uniHosts);
  NetDeviceContainer uniLanDevs = csma.Install(uniLan);

  // IoT LAN
  NodeContainer iotLan;
  iotLan.Add(iotGw); iotLan.Add(iotHosts);
  NetDeviceContainer iotLanDevs = csma.Install(iotLan);

  // ---- Gateways to Core (P2P) ----
  NetDeviceContainer homeCore = p2p.Install(NodeContainer(homeGw, core));
  NetDeviceContainer officeCore = p2p.Install(NodeContainer(officeGw, core));
  NetDeviceContainer uniCore = p2p.Install(NodeContainer(uniGw, core));
  NetDeviceContainer iotCore = p2p.Install(NodeContainer(iotGw, core));

  // ---- IP addressing ----
  Ipv4AddressHelper addr;

  // LANs /24
  addr.SetBase("10.1.1.0", "255.255.255.0"); Ipv4InterfaceContainer ifHomeLan = addr.Assign(homeLanDevs);
  addr.SetBase("10.1.2.0", "255.255.255.0"); Ipv4InterfaceContainer ifOfficeLan = addr.Assign(officeLanDevs);
  addr.SetBase("10.1.3.0", "255.255.255.0"); Ipv4InterfaceContainer ifUniLan = addr.Assign(uniLanDevs);
  addr.SetBase("10.1.4.0", "255.255.255.0"); Ipv4InterfaceContainer ifIotLan = addr.Assign(iotLanDevs);

  // P2P /30
  addr.SetBase("10.255.1.0", "255.255.255.252"); Ipv4InterfaceContainer ifHomeCore = addr.Assign(homeCore);
  addr.SetBase("10.255.2.0", "255.255.255.252"); Ipv4InterfaceContainer ifOfficeCore = addr.Assign(officeCore);
  addr.SetBase("10.255.3.0", "255.255.255.252"); Ipv4InterfaceContainer ifUniCore = addr.Assign(uniCore);
  addr.SetBase("10.255.4.0", "255.255.255.252"); Ipv4InterfaceContainer ifIotCore = addr.Assign(iotCore);

  Ipv4GlobalRoutingHelper::PopulateRoutingTables();

  // ---- Apps (make some traffic) ----
  // 1) Home host H1 -> University host U1 (UDP Echo)
  Ptr<Node> H1 = homeHosts.Get(0);
  Ptr<Node> U1 = uniHosts.Get(0);

  uint16_t echoPort = 9;
  UdpEchoServerHelper echoServer(echoPort);
  ApplicationContainer echoSrvApp = echoServer.Install(U1);
  echoSrvApp.Start(Seconds(1.0));
  echoSrvApp.Stop(Seconds(12.0));

  // U1 address on Uni LAN: first device after GW is index 1
  Ipv4Address u1Addr = U1->GetObject<Ipv4>()->GetAddress(1,0).GetLocal();

  UdpEchoClientHelper echoClient(u1Addr, echoPort);
  echoClient.SetAttribute("MaxPackets", UintegerValue(6));
  echoClient.SetAttribute("Interval", TimeValue(Seconds(1.0)));
  echoClient.SetAttribute("PacketSize", UintegerValue(512));
  ApplicationContainer echoCliApp = echoClient.Install(H1);
  echoCliApp.Start(Seconds(2.0));
  echoCliApp.Stop(Seconds(12.0));

  // 2) IoT I1 -> Home H2 (UDP OnOff to a sink)
  Ptr<Node> I1 = iotHosts.Get(0);
  Ptr<Node> H2 = homeHosts.Get(1);
  uint16_t iotPort = 4000;

  Address sinkAddr (InetSocketAddress (H2->GetObject<Ipv4>()->GetAddress(1,0).GetLocal(), iotPort));
  PacketSinkHelper sinkUdp ("ns3::UdpSocketFactory", sinkAddr);
  ApplicationContainer sinkApp = sinkUdp.Install(H2);
  sinkApp.Start(Seconds(1.0));
  sinkApp.Stop(Seconds(12.0));

  OnOffHelper onoff ("ns3::UdpSocketFactory", sinkAddr);
  onoff.SetAttribute("DataRate", StringValue("2Mbps"));
  onoff.SetAttribute("PacketSize", UintegerValue(300));
  onoff.SetAttribute("OnTime", StringValue("ns3::ConstantRandomVariable[Constant=1]"));
  onoff.SetAttribute("OffTime", StringValue("ns3::ConstantRandomVariable[Constant=0]"));
  ApplicationContainer iotApp = onoff.Install(I1);
  iotApp.Start(Seconds(3.0));
  iotApp.Stop(Seconds(12.0));

  // 3) Office O1 -> University U2 (TCP BulkSend)
  Ptr<Node> O1 = officeHosts.Get(0);
  Ptr<Node> U2 = uniHosts.Get(1);
  uint16_t tcpPort = 5001;

  Address sinkAddrTcp (InetSocketAddress (U2->GetObject<Ipv4>()->GetAddress(1,0).GetLocal(), tcpPort));
  PacketSinkHelper sinkTcp ("ns3::TcpSocketFactory", sinkAddrTcp);
  ApplicationContainer sinkTcpApp = sinkTcp.Install(U2);
  sinkTcpApp.Start(Seconds(1.0));
  sinkTcpApp.Stop(Seconds(12.0));

  BulkSendHelper bulk ("ns3::TcpSocketFactory", sinkAddrTcp);
  bulk.SetAttribute("MaxBytes", UintegerValue(0)); // unlimited
  bulk.SetAttribute("SendSize", UintegerValue(1024));
  ApplicationContainer bulkApp = bulk.Install(O1);
  bulkApp.Start(Seconds(4.0));
  bulkApp.Stop(Seconds(12.0));

  // ---- Tracing ----
  // PCAPs for Wireshark
  p2p.EnablePcapAll("mk-core");
  csma.EnablePcap("mk-home", homeLanDevs.Get(1), true);
  csma.EnablePcap("mk-office", officeLanDevs.Get(1), true);
  csma.EnablePcap("mk-uni", uniLanDevs.Get(1), true);
  csma.EnablePcap("mk-iot", iotLanDevs.Get(1), true);

  // FlowMonitor (for graphs)
  FlowMonitorHelper fmh;
  Ptr<FlowMonitor> fm = fmh.InstallAll();

  // ---- NetAnim (positions + labels) ----
  AnimationInterface anim("multi-kingdom.xml");

  // Place sites in a square and core in the middle
  // Home (top-left)
  anim.UpdateNodeDescription(homeGw, "Home-GW");
  anim.SetConstantPosition(homeGw, 10, 60);
  for (uint32_t i=0;i<homeHosts.GetN();++i){
    anim.UpdateNodeDescription(homeHosts.Get(i), "H"+std::to_string(i+1));
    anim.SetConstantPosition(homeHosts.Get(i), 5 + 8*i, 70);
  }

  // Office (top-right)
  anim.UpdateNodeDescription(officeGw, "Office-GW");
  anim.SetConstantPosition(officeGw, 90, 60);
  for (uint32_t i=0;i<officeHosts.GetN();++i){
    anim.UpdateNodeDescription(officeHosts.Get(i), "O"+std::to_string(i+1));
    anim.SetConstantPosition(officeHosts.Get(i), 85 + 8*i, 70);
  }

  // University (bottom-right)
  anim.UpdateNodeDescription(uniGw, "Uni-GW");
  anim.SetConstantPosition(uniGw, 90, 20);
  for (uint32_t i=0;i<uniHosts.GetN();++i){
    anim.UpdateNodeDescription(uniHosts.Get(i), "U"+std::to_string(i+1));
    anim.SetConstantPosition(uniHosts.Get(i), 85 + 8*i, 10);
  }

  // IoT (bottom-left)
  anim.UpdateNodeDescription(iotGw, "IoT-GW");
  anim.SetConstantPosition(iotGw, 10, 20);
  for (uint32_t i=0;i<iotHosts.GetN();++i){
    anim.UpdateNodeDescription(iotHosts.Get(i), "I"+std::to_string(i+1));
    anim.SetConstantPosition(iotHosts.Get(i), 5 + 8*i, 10);
  }

  // Core in the center
  anim.UpdateNodeDescription(core, "CORE");
  anim.SetConstantPosition(core, 50, 40);

  Simulator::Stop(Seconds(12.0));
  Simulator::Run();

  // Save flow stats
  fm->SerializeToXmlFile("mk-flow.xml", true, true);

  Simulator::Destroy();
  return 0;
}