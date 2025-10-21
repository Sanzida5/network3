package rdtproj;

simple Pc
{
       parameters:
        double timeout @unit(s);
      // <-- Declare the timeout parameter!
       gates:
        input in[];
        output out[];
}
