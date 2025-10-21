package rdtproj;

network MultiRouterNet
{
    submodules:
        s1: Pc {  @display("p=50,400");gates: in[1]; out[1]; }
        r1: Pc { @display("p=370,400");  gates: in[1]; out[1];}
        s2: Pc {  @display("p=50,100");gates: in[1]; out[1]; }
        r2: Pc {  @display("p=370,100");gates: in[1]; out[1]; }
        rtA: RouterPlus {  @display("p=160,250");gates: in[4]; out[4]; }
        rtB: RouterPlus {  @display("p=260,250");gates: in[4]; out[4]; }
    connections allowunconnected:
        // Path s1 → rtA → rtB → r1 (DATA)
        s1.out[0] --> rtA.in[0];
        rtA.out[0] --> rtB.in[0];
        rtB.out[0] --> r1.in[0];
        // ACK: r1 → rtB → rtA → s1
        r1.out[0] --> rtB.in[1];
        rtB.out[1] --> rtA.in[1];
        rtA.out[1] --> s1.in[0];

        // Path s2 → rtA → rtB → r2 (DATA)
        s2.out[0] --> rtA.in[2];
        rtA.out[2] --> rtB.in[2];
        rtB.out[2] --> r2.in[0];
        // ACK: r2 → rtB → rtA → s2
        r2.out[0] --> rtB.in[3];
        rtB.out[3] --> rtA.in[3];
        rtA.out[3] --> s2.in[0];
}
