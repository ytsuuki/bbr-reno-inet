import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.inet.StandardHost;
import inet.node.inet.Router;
import ned.DatarateChannel;


network BbrDumbbellDataDelay
{
    types:
        // Local links (senders/receiver are near the router in the paper's setup)
        channel AccessLink extends DatarateChannel
        {
            datarate = 100Mbps;
            delay = 0ms;
        }

        // Paper: egress htb rate 10Mbit + bfifo byte queue, no propagation delay
        channel ForwardBottleneck extends DatarateChannel
        {
            datarate = 10Mbps;
            delay = 40ms;
        }

        // Paper: ingress netem delay 40ms (one-way, ACK direction), no rate limit
        channel ReverseAckPath extends DatarateChannel
        {
            datarate = 100Mbps;
            delay = 0ms;
        }

    submodules:
        configurator: Ipv4NetworkConfigurator {
            @display("p=500,60");
        }

        clientB: StandardHost {
            numPppInterfaces = 1;
            @display("p=100,180");
        }

        clientR: StandardHost {
            numPppInterfaces = 1;
            @display("p=100,380");
        }

        router1: Router {
            numPppInterfaces = 3;
            @display("p=330,280");
        }

        router2: Router {
            numPppInterfaces = 3;
            @display("p=670,280");
        }

        serverB: StandardHost {
            numPppInterfaces = 1;
            @display("p=900,180");
        }

        serverR: StandardHost {
            numPppInterfaces = 1;
            @display("p=900,380");
        }

    connections:
        clientB.pppg[0] <--> AccessLink <--> router1.pppg[0];
        clientR.pppg[0] <--> AccessLink <--> router1.pppg[1];

        // One-way bottleneck: data forward (10Mbps + queue), ACK reverse (40ms delay only)
        router1.pppg$o[2] --> ForwardBottleneck --> router2.pppg$i[0];
        router2.pppg$o[0] --> ReverseAckPath --> router1.pppg$i[2];

        router2.pppg[1] <--> AccessLink <--> serverB.pppg[0];
        router2.pppg[2] <--> AccessLink <--> serverR.pppg[0];
}
