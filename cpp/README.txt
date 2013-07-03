
1. Place the contents of this directory in <alljoyn_root>/services/notification/cpp

2. In a terminal, run scons in this directory to build the Notification Service library, examples, and tests.
   The products of this process will be placed in:
   build/{OS}/{CPU}/{VARIANT}/dist/notification
     /bin
     /lib
     /inc

3. The liballjoyn_notification.a libary can be linked into applications along with the standard AllJoyn libraries to allow for use of the Notification Service. 

4. To test producing and consuming notifications:
     In one terminal, run the bin/ConsumerService
     In another terminal, run the bin/ProducerService, select the default options or specify custom options
     A notification will be sent from the ProducerService and should be received by the ConsumerService

Notification C++ Sample Descriptions
------------------------------------

ConsumerService - 
		Runs as a consumer of notifications
ProducerService - 
		Allows sending of notifications with either default parameters or customized parameters
ProducerBasic - 
		Simple example that sends a single notification and then exits
TestService - 
		An advanced application that requires developer interaction to setup program flow and customize sending/receiving notifications

	
