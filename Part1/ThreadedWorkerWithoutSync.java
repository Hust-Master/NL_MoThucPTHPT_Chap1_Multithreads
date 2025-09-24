public class ThreadedWorkerWithoutSync extends Thread {
    private ResourcesExploiter rExp;

    public ThreadedWorkerWithoutSync(ResourcesExploiter r) {
        rExp = r;
    }

    @Override
    public void run() {
        for (int i = 0; i < 1000; i++) {
            rExp.exploit();
        }
    }
}
