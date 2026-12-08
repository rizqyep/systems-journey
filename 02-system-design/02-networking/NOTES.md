# Basic Networking for System Design


## First thing First
> Follows Ben Eater's Networking tutorial (https://www.youtube.com/watch?v=MGAaTqFct_I&list=PLowKtXNTBypH19whXTVoG3oKSuOcw_XeW&index=7)

> I started at Lesson 7, since for system design, we basically need the Network through Application layers of OSI (Layer 3 to 7)


## The Internet Protocol 

Now lets see this figure below , how can we connect Ethernet A (left-side) to Ethernet B (right-side)
![Communicate between networks](image_1.png)

Even when the host is already connected for example the ethernet 1 to PTP to Ethernet 2 , is all connected 

You might be thinking that maybe we can connect from Ethernet A to B , just by each host calling other hosts's MAC Address, but well, that won't work, since probing mac address will only works in a local network, and it will fail, since the host cannot find that mac in the local network 

> TL;DR , it's simply an `Ethernet Frame` so it wont get past it

So how can we connect hosts, between networks, using address that will be globally unique and valid?

### IP Address, The new `address` for inter-network connectivity 

Yes, title a bit dramatic, but that's how IP Address born, it borns from the need of `inter network` connection that is unique enough, regulated / network controlled and collision free.

MAC address live in hosts and it's so easy to spoof, so it's not the right choice for an `inter network` connectivity identifier.

IPV4 is basically just a 32 bit addresses, with notation like x.x.x.x, x ranged from 0 to 255 (32 bit right...)


Each network will typically have its 
- Network Address
- Broadcast address
- and also range of ips 

The range are / (slash notation) or formally known as CIDR notation 

For, the previous case, what we need to do is just assign for example network of `172.17.16.0` into Ethernet B 

which later, we can basically just call any hosts there, via `routing` (advanced concept later)

And it will be like this 
![Routing After IP](image_2.png)


# ARP (Address Resolution Protocol)

We alr got an IP, but an IP basically is just your `home address`, once it's alr in your home, we still need to know whose packet does it belongs to , hence `your name` 

Basically the information that get sent with the packet is 

- Destination MAC
- Source MAC
- Destination IP 
- Source IP

and inside a local network, to determine which host should receive it, we use the `Address Resolution Protocol` , the way it works is basically like : 
1. A broadcast is send inside a network asking `which ip owns this MAC Address`?
2. A host answers 
3. that hosts IP will be Paired into its mac, inside the arp table
